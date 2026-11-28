#include <cstddef>
#include <random>
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"
#include <iostream>

#define TIMEOUT_LIMIT 10000000000
#define THRESHOLD 10000000
#define COUNTDOWN_NUM 800000

struct color {
	unsigned char r,g,b;
};

struct image {
	int width, height = 0;
	color* data = nullptr;
};

bool isImageFine(image& img) {
	if (img.width < 1 || img.height < 1 || img.data == nullptr) return false;
	return true;
}

inline double scorepx(color a, color b) {
	float rd = (float)a.r - (float)b.r;
	float gd = (float)a.g - (float)b.g;
	float bd = (float)a.b - (float)b.b;
	return std::sqrt((rd * rd) + (gd * gd) + (bd * bd)) / 441.6729559300637;
}

int main() {
	image src, dst;
	
	src.data = reinterpret_cast<color *>(stbi_load("src.png", &src.width, &src.height, nullptr, 3));
	dst.data = reinterpret_cast<color *>(stbi_load("dst.png", &dst.width, &dst.height, nullptr, 3));

	if (!isImageFine(src) || !isImageFine(dst)) {
		std::cerr << "Something went wrong when loading the images." << std::endl;
		return 1;
	}

	if (src.width != dst.width || src.height != dst.height) {
		std::cerr << "Images have to be the same dimensions for this to work" << std::endl;
		return 1;
	}

	std::random_device rd;
	std::mt19937_64 gen(rd());
	std::uniform_int_distribution<size_t> dist(0, (src.width) * src.height -1);

	long long timeout = TIMEOUT_LIMIT;
	size_t iterations = THRESHOLD;
	int countdown = COUNTDOWN_NUM;
	size_t i = 0;

	while (i < iterations) {
		if (--timeout <= 0) {
			std::cerr << "Operation timed out." << std::endl;
			break;
		}

		size_t a = dist(gen); 
		size_t b = dist(gen);

		if (a == b) continue;

		color ac = src.data[a];
		color bc = src.data[b];

		double os = scorepx(ac, dst.data[a]) * scorepx(bc, dst.data[b]);

		src.data[a] = bc;
		src.data[b] = ac;

		double ns = scorepx(bc, dst.data[a]) * scorepx(ac, dst.data[b]);
		if (ns < os) {
			++i;
		} else {
			src.data[a] = ac;
			src.data[b] = bc;
		}
		--countdown;

		if (countdown == 0) {
			countdown = COUNTDOWN_NUM;
			std::clog << "Iteration: " << TIMEOUT_LIMIT-timeout << ", Swaps: " << i << ", Timout remaining: " << timeout << '.' << std::endl;
		}
	}

	stbi_write_png("out.png", src.width, src.height, 3, reinterpret_cast<unsigned char*>(src.data), src.width * 3);

	stbi_image_free(reinterpret_cast<char*>(src.data));
	stbi_image_free(reinterpret_cast<char*>(dst.data));
}
