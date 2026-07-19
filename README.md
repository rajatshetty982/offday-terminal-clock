# offday-terminal-clock

This is a personal reference archive and buffer file for myself. I wrote this on a rest day just to clear my head, unwind, and to have fun. It is not meant to be a polished showcase, a library, or anything impressive for anyone else. It is just here so I can look back and remember what I was tinkering with when I needed a break.

## Note to Self
The code renders a live terminal analog clock using basic trigonometry. It maps out a circle, groups hands by drawing priority to prevent char masking, and throws in a basic date block near 3 o'clock. 

## Preview
![Terminal Clock Demo](assets/demo.gif)

## Quick Compilation Reminders
Use the script:
```bash
chmod +x run.sh
./run.sh
```

Or just compile manually with the math link flag if the script breaks:
```bash
mkdir -p build
gcc terminal-text-clock.c -o build/clock -lm
./build/clock
```
