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

    More here: https://apxml.com/courses/intro-to-reinforcement-learning/chapter-1-foundations-reinforcement-learning/episodic-vs-continuing-tasks?__cf_chl_f_tk=6A11oFObYM0104D5ugx4_bQI7ACE08dwap7EFWEBR8c-1783016751-1.0.1.1-ufqapq204m7KNfxZ9it_pZdoAtTrH9QehvvKGjn6DbU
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
float q_table[N_STATES][N_ACTIONS] = {0}; //  fills with 0


// 2. Hyperparameters
/*
    learning_rate (α): How much new info overrides old info.
    discount_factor (γ): How much future rewards are valued.
    exploration_prob (ε): Probability of taking a random action.
*/

float learning_rate = 0.1;
float discount_factor = 0.9;
float exploration_prob = 0.5; // starts higher to explore more.

float fire = -100.0f; // The agent made a mistake(died)
float reward_goal = 100.0f; // The agent eat an apple
float reward_step = -1.0f; // Every step the agent takes



static const int clockwise_dir[5][3] = {
    { 0, 0, 0 },   // row 0 — unused
    { 4, 1, 3 },   // row 1 = UP     (dir == 1)
    { 3, 2, 4 },   // row 2 = DOWN   (dir == 2)
    { 1, 3, 2 },   // row 3 = RIGHT  (dir == 3)
    { 2, 4, 1 },   // row 4 = LEFT   (dir == 4)
//    L, S, R   (LEFT, STRAIGHT, RIGHT)
};

struct states { // 0 = Safe, 1 = Danger

    // body and wall hit will be treated as one
    unsigned int danger_straight : 1; // with this we define bit width 2^1 = 2 possible values
    unsigned int danger_right : 1;
    unsigned int danger_left : 1;

    unsigned int food_straight : 1;
    unsigned int food_right : 1;
    unsigned int food_left : 1;
};

int taken_direction(int dir, int action) {
    return clockwise_dir[dir][action];

    // if (action == 1) return dir; // straight 
    // else if (action == 2) return (dir + 1) % 4 + 1; // right
    // else return (dir - 1) % 4 + 1; // left
}