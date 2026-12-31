# Animated-eye source identification notes

The supplied project description says the eye animation came from a public GitHub project, but the exact repository was not supplied and the currently hosted video/poster does not expose the source repository name.

Two close public references were inspected:

1. https://github.com/playfultechnology/esp32-eyes — ESP32/OLED animated eyes; the repository describes joystick inputs and explicitly says it is heavily based on the next project.
2. https://github.com/luisllamasbinaburo/ESP32_Faces — a reusable animated face library for ESP32/Arduino with OLED display adapters.

Both are technically plausible candidates. **Neither is confirmed to be the exact package used in Licheng's video.** This archive does not copy their source files; it provides an independent, minimal reference sketch. To positively identify the original, compare the video’s eye shape/expressions with the candidate demos or recover the original Arduino sketch/library folder from the computer used for the build.

Respect the license of whichever upstream library you eventually confirm and preserve its attribution/license notices if you redistribute any of its source.