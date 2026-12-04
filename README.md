# Thumby Flappy Bird

A small Flappy Bird-style game for the original 72×40 monochrome [Thumby](https://thumby.us/), written in C++ with the Arduino toolchain.

## Controls

- On the title screen, use the on-screen **< / >** controls to cycle through **Classic**, **Improved**, and **Vertical**. Classic is selected by default; tap **A** or **B** to start. For Vertical mode, rotate the Thumby counterclockwise.
- Tap **A** or **B** to start and flap in any mode. Improved and Vertical modes also accept any D-pad direction while playing. Holding a button doesn't keep flapping.
- Avoid the ceiling, the ground, and the pipes. Each pipe you pass is one point.
- After a crash, the 8×8 score screen appears immediately. Use **up/down** to browse score, high score, and run metrics. Tap **A** or **B** to retry.
- **BEST** is kept until the Thumby is powered off.

## Setup

These steps follow the official [Thumby C/C++ environment guide](https://thumby.us/CCPP/Environment-Setup/) and [upload guide](https://thumby.us/CCPP/Uploading-Sketches/), pinned to the versions this project is tested with.

### 1. Install the Arduino IDE

Download it from <https://www.arduino.cc/en/software> and install it.

### 2. Install the RP2040 board package (version 2.2.1)

1. Open **File → Preferences** (on macOS: **Arduino IDE → Settings**).
2. In **Additional boards manager URLs**, add:
   ```
   https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
   ```
3. Open **Tools → Board → Boards Manager**, search for **Raspberry Pi Pico/RP2040** (by Earle F. Philhower, III).
4. Choose version **2.2.1** from the version dropdown and click **Install**.

> **Use 2.2.1, not the latest version.** The Thumby library is old. With package 6.3.2 the screen stays black, while 2.2.1 works. If the IDE offers to upgrade this package, decline.

### 3. Install the two Thumby libraries

Do this for each library:

- GraphicsBuffer: <https://github.com/TinyCircuits/TinyCircuits-GraphicsBuffer-Lib>
- Thumby: <https://github.com/TinyCircuits/TinyCircuits-Thumby-Lib>

1. On the GitHub page, click the green **Code** button, then **Download ZIP**.
2. In the Arduino IDE, choose **Sketch → Include Library → Add .ZIP Library…** and select the downloaded `.zip`.

### 4. Get the code and open the sketch

```sh
git clone <this-repo-url>
```

In the Arduino IDE, open `ThumbyFlappyBird.ino` with **File → Open**. Keep the `.h` files next to it. The IDE compiles them with the sketch.

### 5. Set the board options

Set these under **Tools**:

| Setting    | Value             |
|------------|-------------------|
| Board      | Raspberry Pi Pico |
| CPU Speed  | 125MHz            |
| Flash Size | 2MB (no FS)       |
| Debug Port | Disabled          |
| USB Stack  | Pico SDK          |
| Port       | leave unset for the first upload |

### 6. Upload to the Thumby

The first upload uses BOOTSEL mode:

1. Plug the Thumby into your computer and switch it **off**.
2. Hold **down** on the d-pad.
3. Switch the Thumby **on** while still holding down. Release once a drive named **RPI-RP2** appears on your computer.
4. Click **Upload** in the IDE and wait for **Done uploading**. The game starts on the Thumby.
5. Choose **Tools → Port** and pick the port labeled **Raspberry Pi Pico** (on macOS it looks like `/dev/cu.usbmodem…`).

After that, connect the Thumby with it switched on normally and click **Upload**. You only need BOOTSEL again if an upload fails with an error such as *No drive to deploy*.

**Troubleshooting**

- **Black screen after uploading:** check that the board package is 2.2.1 (step 2) and that the Tools settings match step 5.
- **No RPI-RP2 drive:** try another USB cable (some cables only charge), and keep holding down on the d-pad while you switch the Thumby on.

## Project layout

| File                   | What it does |
|------------------------|--------------|
| `ThumbyFlappyBird.ino` | Arduino entry point: 30 Hz loop, buttons, display, short sounds. |
| `Game.h`               | Physics and game rules in fixed-point integers. No Arduino code. |
| `Canvas.h`             | 72×40 framebuffer with clipping, plus a 3×5 pixel font. |
| `Render.h`             | Draws the title, playing, and game-over screens from the game state. |
| `tests/`               | Tests that run on your computer, using a fake Thumby (`tests/stubs/`). Not part of the firmware. |

## Running the tests

The game logic and drawing code are plain C++, so you can test them on a Mac or Linux machine without a Thumby. From the repo root:

```sh
mkdir -p build
for t in game canvas render app; do
  clang++ -std=c++11 -Wall -Wextra -Werror -fsanitize=address,undefined \
    -Itests/stubs "tests/${t}_test.cpp" -o "build/${t}_test" && "build/${t}_test" || break
done
```

Each suite prints `PASS` lines. These tests don't replace trying the game on a real Thumby.
