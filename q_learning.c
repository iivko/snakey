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

int action;
int current_state;
int next_state;


struct states { // 0 = Safe, 1 = Danger

    // body and wall hit will be treated as one
    unsigned int danger_straight : 1; // with this we define bit width 2^1 = 2 possible values
    unsigned int danger_right : 1;
    unsigned int danger_left : 1;

    unsigned int food_straight : 1;
    unsigned int food_right : 1;
    unsigned int food_left : 1;
};


static const int clockwise_dir[5][3] = {
    { 0, 0, 0 },   // row 0 — unused
    { 4, 1, 3 },   // row 1 = UP     (dir == 1)
    { 3, 2, 4 },   // row 2 = DOWN   (dir == 2)
    { 1, 3, 2 },   // row 3 = RIGHT  (dir == 3)
    { 2, 4, 1 },   // row 4 = LEFT   (dir == 4)
//    L, S, R   (LEFT, STRAIGHT, RIGHT)
};


struct states situation;


int taken_direction(int dir, int action) {
    return clockwise_dir[dir][action];

    // if (action == 1) return dir; // straight 
    // else if (action == 2) return (dir + 1) % 4 + 1; // right
    // else return (dir - 1) % 4 + 1; // left
}

void is_danger(Snake *s, int direction) {
    int danger[2][3] = {0}; 

    // We check the CELLs positions
    danger[0][1] = taken_direction(direction, 1); // Example: taken_direction(1, 2) -> 3(RIGHT)
    danger[0][2] = taken_direction(direction, 2);
    danger[0][0] = taken_direction(direction, 0);


    SnakeBody *head = &s->body[HEAD];

    for (int i = 0; i < 3; i++) {

        int next_pos;
        if (danger[0][i] == UP) {
            next_pos = head->y_pos - 1;
            if (next_pos < 0) {
                danger[1][i] = 1;
            }

            for (int body_part = 1; body_part < s->length; body_part++) {
                if (head->x_pos == s->body[body_part].x_pos && head->y_pos - 1 == s->body[body_part].y_pos) {
                    danger[1][i] = 1;
                }
            }

        } else if (danger[0][i] == DOWN) {
            next_pos = head->y_pos + 1;
            if (next_pos > Y_GRID - 1) {
                danger[1][i] = 1;
            }

            for (int body_part = 1; body_part < s->length; body_part++) {
                if (head->x_pos == s->body[body_part].x_pos && head->y_pos + 1 == s->body[body_part].y_pos) {
                    danger[1][i] = 1;
                }
            }

        } else if (danger[0][i] == RIGHT) {
            next_pos = head->x_pos + 1;
            if (next_pos > X_GRID - 1) {
                danger[1][i] = 1;
            }


            for (int body_part = 1; body_part < s->length; body_part++) {
                if (head->x_pos + 1 == s->body[body_part].x_pos && head->y_pos == s->body[body_part].y_pos) {
                    danger[1][i] = 1;
                }
            }

        } else if (danger[0][i] == LEFT) {
            next_pos = head->x_pos - 1;
            if (next_pos < 0) {
                danger[1][i] = 1;
            }


            for (int body_part = 1; body_part < s->length; body_part++) {
                if (head->x_pos - 1 == s->body[body_part].x_pos && head->y_pos == s->body[body_part].y_pos) {
                    danger[1][i] = 1;
                }
            }
            
        }

    }

    if (danger[1][1] == 1) {
        situation.danger_straight = 1;
    }

    if (danger[1][2] == 1) {
        situation.danger_right = 1;
    }

    if (danger[1][0] == 1) {
        situation.danger_left = 1;
    }

}

void find_food(Snake *s, int direction, Apple *food) {
    int head_x_pos = s->body[0].x_pos;
    int head_y_pos = s->body[0].y_pos;

    int food_x_pos = food->x_pos;
    int food_y_pos = food->y_pos;

    int food_vec[2] = {food_x_pos - head_x_pos, food_y_pos - head_y_pos};
    


    SnakeBody *head = &s->body[HEAD];
    // We will be using dot product
        if (direction == UP) {
            
            // Straight
            if (dot(food_vec, (int[2]){0, -1}) > 0) {
                situation.food_straight = 1;
            }

            // Right
            if (dot(food_vec, (int[2]){1, 0}) > 0) {
                situation.food_right = 1;
            }

            // Left
            if (dot(food_vec, (int[2]){-1, 0}) > 0) {
                situation.food_left = 1;
            }


        } else if (direction == DOWN) {

            // Straight
            if (dot(food_vec, (int[2]){0, 1}) > 0) {
                situation.food_straight = 1;
            }

            // Right
            if (dot(food_vec, (int[2]){-1, 0}) > 0) {
                situation.food_right = 1;
            }

            // Left
            if (dot(food_vec, (int[2]){1, 0}) > 0) {
                situation.food_left = 1;
            }

        } else if (direction == RIGHT) {

            // Straight
            if (dot(food_vec, (int[2]){1, 0}) > 0) {
                situation.food_straight = 1;
            }

            // Right
            if (dot(food_vec, (int[2]){0, 1}) > 0) {
                situation.food_right = 1;
            }

            // Left
            if (dot(food_vec, (int[2]){0, -1}) > 0) {
                situation.food_left = 1;
            }

        } else if (direction == LEFT) {

            // Straight
            if (dot(food_vec, (int[2]){-1, 0}) > 0) {
                situation.food_straight = 1;
            }

            // Right
            if (dot(food_vec, (int[2]){0, -1}) > 0) {
                situation.food_right = 1;
            }

            // Left
            if (dot(food_vec, (int[2]){0, 1}) > 0) {
                situation.food_left = 1;
            }
            
        }
        else {
            
            // Straight
            situation.food_straight = 0;

            // Right
            situation.food_right = 0;

            // Left
            situation.food_left = 0;
        }

}

// well I think this is called state encoding, not really sure though, but
// what it does is that it makes the 6 states that we have into an integer
// that we can use to address our q_table
int state_to_idx() {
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

int argmax_float(float *array, int length) {
    float biggest_num = array[0];
    int biggest_num_idx = 0;

    for (int i = 0; i < length; i++) {
        if (biggest_num < array[i]) {
            biggest_num = array[i];
            biggest_num_idx = i;
        }
        continue;
    }

    return biggest_num_idx;
}


int q_learning(Snake *s, int *direction, Apple *food) {
    int new_direction = 0;
    int reward = 0;
    
    int current_snake_score = s->score;
    int reward_snake_score;

    if (rand_double() < exploration_prob) {
        action = random_int(0, N_ACTIONS - 1);
    }
    else {
        action = argmax_float(q_table[current_state], N_ACTIONS);
    }

    // Converting action into new direction
    new_direction = taken_direction(*direction, action);
    *direction = new_direction;

    // Executing the action
    reward_snake_score = snake_game_logic(s, new_direction, food);
    if (reward_snake_score == 1) {
        reward = fire;
        // terminal update
        q_table[current_state][action] += learning_rate * (reward - q_table[current_state][action]);

        return 1;
    }
    else if (s->score > current_snake_score) {
        reward = reward_goal;
    }
    else {
        reward = reward_step;
    }

    next_state = get_state(s, new_direction, food);

    
    // Bellman equation
    q_table[current_state][action] += learning_rate * (
        reward + discount_factor * q_table[next_state][argmax_float(q_table[next_state], N_ACTIONS)]
        - q_table[current_state][action]
    );

    current_state = next_state;

    return 0;

}
