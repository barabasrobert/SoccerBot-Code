# Bipedal Soccer Bot

Simple bipedal soccer robot using Arduino, Pixy2 camera and four servos.  
Detects an orange ball and a blue goalkeeper, walks towards the ball and tries to go around the keeper.

## Hardware

- Arduino Uno
- Pixy2 camera
- 4 HS-422 servos (2 for each hip/foot)
- 3D-printed chassis and camera mount
- powerbank

## Pinout

Servos
Hip Left: Pin 2  
Hip Right: Pin 3  
Foot Left: Pin 4  
Foot Right: Pin 5

Pixy2  
SPI interface (pins: MOSI 11, MISO 12, SCK 13, CS 10)

## How it works

1. Pixy2 continuously scans for colored objects (trained signatures)
   - Signature 2 = orange ball
   - Signature 6 = blue goalkeeper

2. Logic:
   - Two objects detected, goes to the ball
   - Only ball, walks towards and centers it
   - Only keeper, tries to walk around
   - Nothing detected, walks forward and turns left slowly (search pattern)
3. Very basic open-loop walking and turning

## Current behavior

- Tracks and approaches orange ball when visible
- Attempts to walk past the blue goalkeeper
- Searches by walking and turning when no objects are seen
- Very sensitive to lighting conditions and floor surface

This project was a team effort. The mechanical design and electronics were mostly handled by the other members. I was responsible for the main programming and the motion logic.
