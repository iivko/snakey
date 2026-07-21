#ifndef LOOP_H
#define LOOP_H

#define MOVE_INTERVAL_MS 90 // ms — human play + watchable AI speed

// Turbo training: AI steps simulated per rendered frame (~60 fps ≈ 120k steps/s)
#define TURBO_STEPS_PER_FRAME 2000

#define QTABLE_PATH "qtable.bin"

void loop(void);

#endif
