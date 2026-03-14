#include <Arduino.h>
#include <Robot.h>
#include <Servo.h>
#include <Pixy2.h>
#include <SPI.h>

Pixy2 pixy;

// Move towards the ball
// @param x X-coordinate of the ball
// @param width Width of the ball
void gotoBall(uint16_t x, uint16_t width) {
    if (x < (158 - (width / 2))) {
        turnLeft(50);
    } else if (x > (158 + (width / 2))) {
        turnRight(50);
    } else {
        walkStep();
    }
}

// Move to the right of the keeper
// @param x X-coordinate of the keeper
// @param width Width of the keeper
void gotoKeeper(uint16_t x, uint16_t width) {
    if (x > (158 - width / 3) || x < (158 + width / 3)) {
        walkStep();
    } else {
        turnRight(50);
    }
}

void setup() {
    Serial.begin(115200);
    pixy.init();
    start();
    delay(5000);
}

void loop() {

    pixy.ccc.getBlocks();

    // If two objects are found, check which one is the ball
    if (pixy.ccc.getBlocks() == 2) {
        if (pixy.ccc.blocks[0].m_signature == 2) {
            gotoBall(pixy.ccc.blocks[0].m_x, pixy.ccc.blocks[0].m_width);
        }
        if (pixy.ccc.blocks[1].m_signature == 2) {
            gotoBall(pixy.ccc.blocks[1].m_x, pixy.ccc.blocks[0].m_width);
        }
    }

    // If only one object is found, check if it is the ball or the keeper
    if (pixy.ccc.getBlocks() == 1) {
        if (pixy.ccc.blocks[0].m_signature == 2) {
            gotoBall(pixy.ccc.blocks[0].m_x, pixy.ccc.blocks[0].m_width);
        }
        if (pixy.ccc.blocks[0].m_signature == 6) {
            gotoKeeper(pixy.ccc.blocks[0].m_x, pixy.ccc.blocks[0].m_width);
        }
    }

    // If no object is found, make a left turn
    if (pixy.ccc.getBlocks() == 0) {
        walkStep();
        turnLeft(75);
    }
}
