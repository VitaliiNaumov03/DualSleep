# DualSleep

If you use a Sony controller on your PC via a cable, you may have noticed that some games or applications leave the backlight on after you close them, and the controller does not switch to the pulsing orange charging mode.

You can solve this problem by disconnecting the controller cable from your PC, but doing this after every gaming session is quite annoying.
Personally, I always keep the controller connected to my PC so I don't have to worry about its battery charge or compatibility issues in some games.

A more convenient solution is to use DualSleep.

## How to use

Close all games/apps that control the gamepad and simply launch DualSleep. The controller backlight will immediately switch to charging mode and turn off completely when PC is shut down.

## How it was created

Since Sony's official library for managing its gamepads is not publicly available, the byte sequence for turning off the backlight was obtained from the official PlayStation Accessories app. After closing, it sends a command that correctly turns off the gamepad backlight regardless of which program or game originally set it.

I intercepted this command using a USB sniffer and recreated it as a script. It is an exact copy of the original, so it shouldn't break anything.

## DualSense Edge & DualShock 4 support

The script was tested on regular DualSense controller as it's the only controller I own. To test it on other models, Product ID should be changed to:
* **DualSense Edge**: `0DF2`
* **DualShock 4**: 	`05C4`

Vendor ID should be left as is.

## Building from source

```
cmake -S . -B build
cmake --build build
```