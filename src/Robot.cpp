#include <Robot.h>

// Servo objects for the hips and feet
Servo hipL;
Servo hipR;
Servo footL;
Servo footR;

// Initialization function that sets the servos to their starting positions
void start() {
    hipL.attach(2);
    hipR.attach(3);
    footL.attach(4);
    footR.attach(5);
    hipL.write(70);
    hipR.write(50);
    footL.write(92);
    footR.write(107);
}

// Function to perform a forward step
void walkStep() {
    int servoFootR = 107;
    int servoFootL = 92;
    int servoHipL = 70;

    // Shift weight to left foot (right foot is lifted)
    while (servoFootR >= 37 || servoFootL >= 52) {
        if (servoFootR >= 37) {
            footR.write(servoFootR);
        }
        servoFootR--;
        if (servoFootL >= 52) {
            footL.write(servoFootR);
        }
        servoFootL--;
        delay(10);
    }

    int servoHipR = 50;
    servoFootR = 37;

    // Move the hips forward and align the right leg
    while (servoHipR >= 28 || servoFootR <= 107 || servoHipL >= 50) {
        if (servoHipL >= 50) {
            hipL.write(servoHipL);
        }
        servoHipL--;
        if (servoHipR >= 28) {
            hipR.write(servoHipR);
        }
        servoHipR--;
        if (servoFootR <= 107) {
            footR.write(servoFootR);
        }
        servoFootR++;
        delay(20);
    }

    // Lower left foot to the ground
    servoFootL = 67;
    while (servoFootL <= 92) {
        footL.write(servoFootL);
        servoFootL++;
        delay(20);
    }

    servoFootR = 107;
    servoFootL = 92;

    // Shift weight to right foot (left foot is lifted)
    while (servoFootR <= 135 || servoFootL <= 160) {
        if (servoFootR <= 135) {
            footR.write(servoFootR);
        }
        servoFootR++;
        if (servoFootR <= 160) {
            footL.write(servoFootL);
        }
        servoFootL++;
        delay(10);
    }

    // Right hip
    servoHipR = 28;
    // Left hip
    servoHipL = 40;
    // Left foot
    servoFootL = 135;

    // Move hips and align the left leg
    while (servoHipR <= 47 || servoHipL <= 66 || servoFootL >= 92) {
        if (servoHipR <= 47) {
            hipR.write(servoHipR);
        }
        servoHipR++;
        if (servoHipL <= 66) {
            hipL.write(servoHipL);
        }
        servoHipL++;
        if (servoFootL >= 92) {
            footL.write(servoFootL);
        }
        servoFootL--;

        delay(20);
    }

    servoFootR = 135;

    // Lower right foot to the ground until servos return to their starting positions
    while (servoFootR >= 107) {
        footR.write(servoFootR);
        servoFootR--;
        delay(20);
    }
}

// Function for a left turn with turn angle 0-100%
void turnLeft(int turn) {

    if (turn > 100 || turn < 0) {
        return;
    }

    turn = map(turn, 0, 100, 0, 30);

    int servoPosFoot_R = 107;
    int servoPosFoot_L = 92;

    // Bend both feet to the left, right leg is lifted
    while (servoPosFoot_R <= 135 || servoPosFoot_L <= 160) {

        if (servoPosFoot_R <= 135) {
            footR.write(servoPosFoot_R);
        }

        if (servoPosFoot_L <= 160) {
            footL.write(servoPosFoot_L);
        }

        servoPosFoot_L++;
        servoPosFoot_R++;
    }

    delay(1000);
    int servoPosHip_L = 70;
    servoPosFoot_L = 160;

    // Move the left hip until target angle is reached and rotate the left foot back to starting position
    while (servoPosHip_L <= 70 + turn || servoPosFoot_L >= 92) {

        if (servoPosHip_L <= 70 + turn) {
            hipL.write(servoPosHip_L);
        }

        if (servoPosFoot_L >= 92) {
            footL.write(servoPosFoot_L);
        }

        servoPosHip_L++;
        servoPosFoot_L--;
    }

    delay(500);
    servoPosFoot_R = footR.read();

    // Right foot back to starting position, left leg touches the ground
    while (servoPosFoot_R >= 107) {
        footR.write(servoPosFoot_R);
        servoPosFoot_R--;
        delay(20);
    }

    servoPosFoot_R = footR.read();
    servoPosFoot_L = footL.read();

    // Bend both feet to the right, left leg is lifted
    while (servoPosFoot_R >= 30 || servoPosFoot_L >= 62) {

        if (servoPosFoot_R >= 30) {
            footR.write(servoPosFoot_R);
        }

        if (servoPosFoot_L >= 62) {
            footL.write(servoPosFoot_L);
        }

        servoPosFoot_L--;
        servoPosFoot_R--;
    }
    delay(500);

    servoPosHip_L = hipL.read();
    servoPosFoot_R = footL.read();

    // Move the left hip until starting angle is reached and rotate the right foot back to starting position
    while (servoPosHip_L >= 70 || servoPosFoot_R <= 107) {

        if (servoPosHip_L >= 70) {
            hipL.write(servoPosHip_L);
        }

        if (servoPosFoot_R <= 107) {
            footR.write(servoPosFoot_R);
        }

        servoPosFoot_R++;
        servoPosHip_L--;
        delay(20);
    }
    servoPosFoot_L = footL.read();

    // Left foot back to starting position, both legs on the ground
    while (servoPosFoot_L <= 92) {
        footL.write(servoPosFoot_L);
        servoPosFoot_L++;
        delay(20);
    }
}

// Function for a right turn with turn angle 0-100%
void turnRight(int turn) {

    if (turn > 100 || turn < 0) {
        return;
    }

    turn = map(turn, 0, 100, 0, 30);
    int servoPosFoot_R = 107;
    int servoPosFoot_L = 92;

    // Bend both feet to the right, left leg is lifted
    while (servoPosFoot_R >= 30 || servoPosFoot_L >= 62) {

        if (servoPosFoot_R >= 30) {
            footR.write(servoPosFoot_R);
        }

        if (servoPosFoot_L >= 62) {
            footL.write(servoPosFoot_L);
        }

        servoPosFoot_L--;
        servoPosFoot_R--;
    }

    delay(1000);
    int servoPosHip_R = 50;
    servoPosFoot_R = 30;

    // Move the right hip until target angle is reached and rotate the right foot back to starting position
    while (servoPosHip_R >= 50 - turn || servoPosFoot_R <= 107) {

        if (servoPosHip_R >= 50 - turn) {
            hipR.write(servoPosHip_R);
        }

        if (servoPosFoot_R <= 107) {
            footR.write(servoPosFoot_R);
        }

        servoPosHip_R--;
        servoPosFoot_R++;
    }

    delay(500);
    servoPosFoot_L = footL.read();

    // Left foot back to starting position, left leg on the ground
    while (servoPosFoot_L <= 92) {
        footL.write(servoPosFoot_L);
        servoPosFoot_L++;
        delay(20);
    }

    servoPosFoot_R = footR.read();
    servoPosFoot_L = footL.read();

    // Bend both feet to the left, right leg is lifted
    while (servoPosFoot_R <= 138 || servoPosFoot_L <= 160) {

        if (servoPosFoot_R <= 138) {
            footR.write(servoPosFoot_R);
        }

        if (servoPosFoot_L <= 160) {
            footL.write(servoPosFoot_L);
        }

        servoPosFoot_L++;
        servoPosFoot_R++;
    }

    delay(500);

    servoPosHip_R = hipR.read();
    servoPosFoot_L = footL.read();

    // Move the right hip until starting angle is reached and rotate the left foot back to starting position
    while (servoPosHip_R <= 50 || servoPosFoot_L >= 92) {

        if (servoPosHip_R <= 50) {
            hipR.write(servoPosHip_R);
        }

        if (servoPosFoot_L >= 92) {
            footL.write(servoPosFoot_L);
        }

        servoPosFoot_L--;
        servoPosHip_R++;
        delay(20);
    }

    servoPosFoot_R = footR.read();

    // Right foot back to starting position, both feet on the ground
    while (servoPosFoot_R >= 107) {
        footR.write(servoPosFoot_R);
        servoPosFoot_R--;
        delay(20);
    }
}
