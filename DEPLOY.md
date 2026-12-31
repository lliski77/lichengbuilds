# Deployment and maintenance

This portfolio is published with GitHub Pages from the repository root on the `main` branch.

## Media assets

The site reuses the five original demonstration videos and poster images already stored in `assets/videos/` and `assets/posters/`. Preserve those directories when updating the site. The optimized portrait is stored at `assets/images/licheng-portrait.webp`; retain the existing `assets/images/og.png` as well.

## Project source notes

The repository did not contain the original source files for the filmed builds. The code in `projects/` is documented reference code reconstructed from the available descriptions and footage, not recovered copies of the original sketches or tutorial scripts. Each project README identifies assumptions, including example pin assignments.

Before using any sketch on hardware, check the pin map and display/controller model against the actual build. The reference code has been syntax-checked but not bench-tested on the original electronics.