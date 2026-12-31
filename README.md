# Licheng Builds — interactive portfolio

A responsive, project-first engineering portfolio for Licheng Liu. The site focuses on five hands-on electronics and computer-vision projects, with the original demonstration videos retained as the primary project evidence.

## What is included

- `index.html`, `styles.css`, `script.js` — the website and its interactions.
- An animated, CSS-built 3D-printer scene in the hero, with pause and reprint controls.
- An interactive OLED expression demo with Idle, Happy, and Wow settings.
- Pointer tilt on the fabrication visual, plus scroll reveals on project cards.
- `projects/` — five project case-study READMEs and documented reference code.
- A `Currently Working On` section covering Mission Possible CAD/fabrication, iMAPLe RGB-thermal dataset quality control, and independent science-fair experimental planning.
- `DEPLOY.md` — deployment and asset notes.

The original 592×1128 portrait is displayed only in the About section, at its natural proportions and without image filters. Social preview metadata uses the existing `assets/images/og.png`.

## Original media

The five MP4 demonstration videos and five poster images remain in the repository under:

- `assets/videos/`
- `assets/posters/`

Do not remove those folders when updating the website.

## Source provenance

The original repository did not contain the sketches/scripts used for the filmed builds. The code in `projects/` is therefore documented reference code reconstructed from the project's written descriptions and available footage. It is not represented as the exact original code. Read each project's README for assumptions and attribution notes.

## Interactive fabrication visual

The hero printer is a lightweight HTML/CSS animation, not a live printer feed or a calibrated 3D model. The current-work section uses original SVG diagrams: the RGB/thermal pair is illustrative, and the science-fair schematic describes a proposed system rather than a built apparatus. Visitors can pause or restart its motion, tilt the scene with a mouse, and change the OLED face expression shown on the miniature printed enclosure. Motion respects the user's reduced-motion setting.
