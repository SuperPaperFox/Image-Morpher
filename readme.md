# Image Morpher!

What does it do? Basically, it's randomly shuffle an image and see if it looks like another image.
And if it looks more like the image it's trying to reach, it'll keep it. Otherwise it resets.

### Compilation

It's a single file program that has all its headers already provided.
Just download the repo and use your favorite C++ compiler.
(note, this  was made with the assumption that it'll be used with a medium-to-high end 64 bit machine)

### Usage

First, give it a source image named "src.png", it can be anything!
The source image is the one it'll modify (note, it'll leave the file itself untouched).
Then give it a target image named "dst.png".
Both images need the EXACT same resolution.
It'll try to get as close to that image as possible.

Run it and wait, it'll make an image even if it does or doesn't time out.
Finally, open out.png and see the result!