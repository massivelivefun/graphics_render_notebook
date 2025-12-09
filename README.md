# Graphics Render Notebook

- My collection of experiments with rendering images using CPU and GPU rasterization and rendering techniques

## GPU Rendering

- Images that were generated using GPU rendering
- Coming soon...

## CPU Rendering

- Images that were generated using CPU rendering

### PPM File Experiments

- Images that were encoded as PPM files, then were used to generate videos and gifs using ffmpeg

#### Plasma_Single
<img src="render/gifs/plasma_single.gif" width="256" alt="Plasma_Single">

```bash
g++ -O3 -o build/cpp/plasma_single src/plasma_single.cpp -lm
build/cpp/plasma_single output/plasma_single
ffmpeg -framerate 60 -i output/plasma_single/output-%03d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/plasma_single.mp4
ffmpeg -i render/videos/plasma_single.mp4 -vf "scale=1024:1024" render/gifs/plasma_single.gif
```

#### Plasma_Multi
<img src="render/gifs/plasma_multi.gif" width="256" alt="Plasma_Multi">

```bash
g++ -O3 -o build/cpp/plasma_multi src/plasma_multi.cpp -lm
build/cpp/plasma_multi output/plasma_multi
ffmpeg -framerate 60 -i output/plasma_multi/output-%03d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/plasma_multi.mp4
ffmpeg -i render/videos/plasma_multi.mp4 -vf "scale=1024:1024" render/gifs/plasma_multi.gif
```

#### Checkerboard
<img src="render/gifs/checkerboard.gif" width="240" alt="Checkerboard">

```bash
gcc -O3 -o build/c/checkerboard src/checkerboard.c -lm
build/c/checkerboard output/checkerboard
ffmpeg -framerate 60 -i output/checkerboard/output-%02d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/checkerboard.mp4
ffmpeg -i render/videos/checkerboard.mp4 -vf "scale=960:540" render/gifs/checkerboard.gif
```
