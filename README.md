# Graphics Render Notebook

- My collection of experiments with rendering images using CPU and GPU rasterization and rendering techniques

## GPU Rendering

- Images that were generated using GPU rendering
- Coming soon...

## CPU Rendering

- Images that were generated using CPU rendering

### PPM File Experiments

- Images that were encoded as PPM files, then were used to generate videos and gifs using ffmpeg

#### Split
<img src="render/gifs/split.gif" width="256" alt="Split">

```bash
make
make run arg=split args=output/split
ffmpeg -framerate 60 -i output/split/output-%03d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/split.mp4
ffmpeg -i render/videos/split.mp4 -vf "scale=1024:1024" render/gifs/split.gif
```

#### Rocaille
<img src="render/gifs/rocaille.gif" width="256" alt="Rocaille">

```bash
make
make run arg=rocaille args=output/rocaille
ffmpeg -framerate 60 -i output/rocaille/output-%03d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/rocaille.mp4
ffmpeg -i render/videos/rocaille.mp4 -vf "scale=1024:1024" render/gifs/rocaille.gif
```

#### Nova
<img src="render/gifs/nova.gif" width="256" alt="Nova">

```bash
make
make run arg=nova args=output/nova
ffmpeg -framerate 60 -i output/nova/output-%03d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/nova.mp4
ffmpeg -i render/videos/nova.mp4 -vf "scale=1024:1024" render/gifs/nova.gif
```

#### Plasma
<img src="render/gifs/plasma.gif" width="256" alt="Plasma">

```bash
make
make run arg=plasma args=output/plasma
ffmpeg -framerate 60 -i output/plasma/output-%03d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/plasma.mp4
ffmpeg -i render/videos/plasma.mp4 -vf "scale=1024:1024" render/gifs/plasma.gif
```

#### Checkerboard
<img src="render/gifs/checkerboard.gif" width="240" alt="Checkerboard">

```bash
make
make run arg=checkerboard args=output/checkerboard
ffmpeg -framerate 60 -i output/checkerboard/output-%02d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/checkerboard.mp4
ffmpeg -i render/videos/checkerboard.mp4 -vf "scale=960:540" render/gifs/checkerboard.gif
```
