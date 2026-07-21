#include <stdbool.h>
#include <stdio.h>

#include "config.h"
#include "snake.h"
#include "q_learning.h"


/*
    Key Components of Q-Learning

    Agent
    The agent is the learner or decision-making system. It observes the environment and takes actions. For example, in a navigation problem, the agent could be a robot moving through a grid.

    Environment
    The environment is everything the agent interacts with. It defines the problem's rules and determines the outcome of each action.

    State
    A state represents the agent's current condition or situation. For instance, if a robot is moving in a maze, each position in the maze represents a different state.

    Action
    An action is a possible move the agent can make in a given state. Examples include moving left, right, forward, or backward.

    Reward
    After performing an action, the agent receives a reward from the environment. Rewards guide the learning process. Positive rewards encourage certain behaviors, while negative rewards discourage them.

    reference from where is taken: https://www.simplilearn.com/tutorials/machine-learning-tutorial/what-is-q-learning

*/


// 1. Enviroment - is created by the number of states, actions, goal state and the Q-table.
/*
    In RL we have 2 types of tasks - Episodic tasks vs Continuing tasks

    1. Episodic tasks — these end. There's a natural stopping point (a terminal state / goal state), the episode finishes, and things reset to start fresh.
    2. Continuing tasks — these don't end. They go on indefinitely with no terminal state / goal state, no reset.

    Our is Episodic, because our snake spawns, eats and dies. Then the same thing again.

    More here: https://apxml.com/courses/intro-to-reinforcement-learning/chapter-1-foundations-reinforcement-learning/episodic-vs-continuing-tasks
*/

// danger straight, danger right, danger left         (3 bits)
// food straight, food right, food left               (3 bits)
#define N_STATES (1 << 6) // shifts the bit 1 left by 6 positions, giving 64 (2^6).

#define N_ACTIONS 3 // We have 3 actions (turn-left / go-straight / turn-right), thats how we prevent the illegal 180° reversal.


/*
    What is a Q-table?
    The Q-table is essentially a memory structure where the agent stores information about which actions yield the best rewards in each state.
    It is a table of Q-values representing the agent's understanding of the environment.
    As the agent explores and learns from its interactions with the environment, it updates the Q-table.
    The Q-table helps the agent make informed decisions by showing which actions are likely to lead to better rewards.

    Structure of a Q-table:

     - Rows represent the states.
     - Columns represent the possible actions.
     - Each entry in the table corresponds to the Q-value for a state-action pair.

    Reference: https://www.geeksforgeeks.org/machine-learning/q-learning-in-python/
*/
static float q_table[N_STATES][N_ACTIONS]; // zero-initialized


// 2. Hyperparameters
/*
    learning_rate (α): How much new info overrides old info.
    discount_factor (γ): How much future rewards are valued.
    exploration_prob (ε): Probability of taking a random action.
*/

static const float learning_rate = 0.1f;
static const float discount_factor = 0.95f;

// ε-greedy exploration: start fully random, shrink a little after every
// episode, and never drop below the floor so the agent keeps probing.
#define EPSILON_START 1.0f
#define EPSILON_DECAY 0.995f
#define EPSILON_MIN 0.001f

float exploration_prob = EPSILON_START;
int q_episodes = 0;

static const float fire = -100.0f;        // The agent made a mistake(died)
static const float reward_goal = 100.0f;  // The agent eat an apple
static const float reward_step = -1.0f;   // Every step the agent takes


struct states { // 0 = Safe, 1 = Danger

    // body and wall hit will be treated as one
    unsigned int danger_straight : 1; // with this we define bit width 2^1 = 2 possible values
    unsigned int danger_right : 1;
    unsigned int danger_left : 1;

    unsigned int food_straight : 1;
    unsigned int food_right : 1;
    unsigned int food_left : 1;
};

static struct states situation;


static const int clockwise_dir[5][3] = {
    { 0, 0, 0 },   // row 0 — unused
    { 4, 1, 3 },   // row 1 = UP     (dir == 1)
    { 3, 2, 4 },   // row 2 = DOWN   (dir == 2)
    { 1, 3, 2 },   // row 3 = RIGHT  (dir == 3)
    { 2, 4, 1 },   // row 4 = LEFT   (dir == 4)
//    L, S, R   (LEFT, STRAIGHT, RIGHT)
};


int taken_direction(int dir, int action) {
    return clockwise_dir[dir][action];
}

// A cell kills the snake if it's off the grid or covered by the body.
// The tail tip does NOT count: it vacates its cell on the same tick the
// head would arrive. (When the snake has just eaten, the duplicated tail
// segment keeps that cell marked as blocked — see the growth code in
// snake.c — so this stays exact in every case.)
static bool cell_is_deadly(Snake *s, int x, int y) {
    if (x < 0 || x > X_GRID - 1 || y < 0 || y > Y_GRID - 1) {
        return true;
    }

    for (int i = 1; i < s->length - 1; i++) {
        if (x == s->body[i].x_pos && y == s->body[i].y_pos) {
            return true;
        }
    }

    return false;
}

static void is_danger(Snake *s, int direction) {
    SnakeBody *head = &s->body[HEAD];

    for (int action = 0; action < N_ACTIONS; action++) {
        int dir = taken_direction(direction, action);
        bool deadly = cell_is_deadly(s, head->x_pos + DIR_DX[dir],
                                        head->y_pos + DIR_DY[dir]);

        switch (action) {
        case 0: situation.danger_left = deadly; break;
        case 1: situation.danger_straight = deadly; break;
        case 2: situation.danger_right = deadly; break;
        }
    }
}

// Which side of the head the food is on, relative to the direction of
// travel. Diagonal food sets two bits (e.g. ahead-right = straight + right).
static void find_food(Snake *s, int direction, Apple *food) {
    if (!food->is_spawned) {
        return; // no food on the board -> all three bits stay 0
    }

    int fx = food->x_pos - s->body[HEAD].x_pos;
    int fy = food->y_pos - s->body[HEAD].y_pos;

    int dx = DIR_DX[direction];
    int dy = DIR_DY[direction];

    // We will be using dot product: forward is (dx, dy); with y growing
    // downward the snake's right-hand side is (-dy, dx) and its left is
    // (dy, -dx). A positive dot product means the food has a component on
    // that side.
    situation.food_straight = fx * dx + fy * dy > 0;
    situation.food_right    = fx * -dy + fy * dx > 0;
    situation.food_left     = fx * dy + fy * -dx > 0;
}

// well I think this is called state encoding, not really sure though, but
// what it does is that it makes the 6 states that we have into an integer
// that we can use to address our q_table
static int state_to_idx(void) {
    int idx = 0;

    // I should've used array inside the struct....
    idx = (idx << 1) | situation.danger_straight;
    idx = (idx << 1) | situation.danger_right;
    idx = (idx << 1) | situation.danger_left;
    idx = (idx << 1) | situation.food_straight;
    idx = (idx << 1) | situation.food_right;
    idx = (idx << 1) | situation.food_left;

    return idx;
}

int get_state(Snake *s, int direction, Apple *food) {
    // Reset situation
    situation.danger_straight = 0;
    situation.danger_right = 0;
    situation.danger_left = 0;
    situation.food_straight = 0;
    situation.food_right = 0;
    situation.food_left = 0;

    // Check if there is danger in-front of it, left of it or right of it
    is_danger(s, direction);

    // On which side of the snake head is the food closer
    find_food(s, direction, food);

    return state_to_idx();
}

// argmax with uniform random tie-breaking (reservoir sampling), so a fresh
// all-zero table doesn't permanently favor turning left.
static int argmax_float(const float *array, int length) {
    int best = 0;
    int ties = 1;

    for (int i = 1; i < length; i++) {
        if (array[i] > array[best]) {
            best = i;
            ties = 1;
        } else if (array[i] == array[best]) {
            ties++;
            if (random_int(1, ties) == 1) {
                best = i;
            }
        }
    }

    return best;
}

int q_learning(Snake *s, int *direction, Apple *food) {
    // 1. Observe the current state FRESH every tick. Resets, mode switches
    //    and food respawns are all picked up automatically this way — no
    //    stale carried-over state.
    int state = get_state(s, *direction, food);

    // 2. ε-greedy action selection
    int action;
    if (rand_double() < exploration_prob) {
        action = random_int(0, N_ACTIONS - 1);
    } else {
        action = argmax_float(q_table[state], N_ACTIONS);
    }

    // 3. Execute the action (and hand the taken direction back to the loop)
    int new_direction = taken_direction(*direction, action);
    *direction = new_direction;

    int score_before = s->score;
    int died = snake_game_logic(s, new_direction, food);

    // 4. Learn from what happened
    if (died == 1) {
        // Terminal update: there is no next state after a crash, so no
        // discounted bootstrap term — just the penalty.
        q_table[state][action] += learning_rate * (fire - q_table[state][action]);

        q_episodes++;
        exploration_prob *= EPSILON_DECAY;
        if (exploration_prob < EPSILON_MIN) {
            exploration_prob = EPSILON_MIN;
        }

        return 1;
    }

    float reward = s->score > score_before ? reward_goal : reward_step;
    int next_state = get_state(s, new_direction, food);

    // Bellman equation
    q_table[state][action] += learning_rate * (
        reward + discount_factor * q_table[next_state][argmax_float(q_table[next_state], N_ACTIONS)]
        - q_table[state][action]
    );

    return 0;
}

void save_q_table(const char *path) {
    FILE *f = fopen(path, "wb");
    if (f == NULL) {
        return;
    }

    fwrite(q_table, sizeof(q_table), 1, f);
    fwrite(&exploration_prob, sizeof(exploration_prob), 1, f);
    fwrite(&q_episodes, sizeof(q_episodes), 1, f);
    fclose(f);
}

int load_q_table(const char *path) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) {
        return 0;
    }

    int ok = fread(q_table, sizeof(q_table), 1, f) == 1 &&
             fread(&exploration_prob, sizeof(exploration_prob), 1, f) == 1 &&
             fread(&q_episodes, sizeof(q_episodes), 1, f) == 1;
    fclose(f);

    if (!ok) {
        // corrupt / truncated file: start over from a blank slate
        for (int st = 0; st < N_STATES; st++) {
            for (int a = 0; a < N_ACTIONS; a++) {
                q_table[st][a] = 0.0f;
            }
        }
        exploration_prob = EPSILON_START;
        q_episodes = 0;
    }

    return ok;
}
