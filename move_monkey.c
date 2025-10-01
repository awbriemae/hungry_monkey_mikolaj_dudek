#include <stdlib.h>
#include <stdio.h>
// WOAH MATHS!!!!!!!!!!!!!!!! use htis for (abs)
#include <math.h>
#include "hungry_monkey.h"

/*
This algorithm is a static optimal approach as far as I am concerned
I kinda based this on how I would do pathfinding in a game where tiles award points
not many games that do that but maybe in like a bad plants vs zombies spin off :D
*/

// this is a struct for a "treat" event
typedef struct {
    // get how many times a move will happen before it reaches the bottom row
    int treat_time;
    //  which column the treat is
    int treat_col;
} Event;

// Compare events by their arrival time (and then by column)
// this function compares two different events
// it takes in two events as arguments

// const says that it wont be modified by this and qsort needs that
// there was an error when i didnt have it const so please dont kill me if im wrong
int compare_event(const void *a, const void *b) {
    // create le event 1 ( pointer )
    const Event *event_a = (const Event *) a;
    // create le event 2 ( pointer )
    const Event *event_b = (const Event *) b;
    // if the times are different
    if (event_a->treat_time != event_b->treat_time)
    {
        // return the difference
        return event_a->treat_time - event_b->treat_time;
        // this is so teh earlier times are sorted first
    }
    return event_a->treat_col - event_b->treat_col;
}

/* 
i use recursion to check each event length starting from where we are
events is an array of events sorted by time
count is the total number of events that exist
start is the index to start looking in the array
current_time is the current time which is how many moves have passed
current_col is the column position were at
*/
static int best_chain_from(Event *events, int count, int start, int current_time, int current_col) {
    // initiialize the best
    //were gonna return this lil guy later
    int best = 0;
    for (int i = start; i < count; i++) 
    {
        // here i check if event "i" is reachable which means that 
        // the available time minus current time covers the distance
        if ( (events[i].treat_time - current_time) >= abs(events[i].treat_col - current_col) ) 
        {
            // here is the recursive part its really cool i think
            // maybe you dont think so but that would make me sad
            int chain = 1 + best_chain_from(events, count, i + 1, events[i].treat_time, events[i].treat_col);
            if (chain > best)
            // replace it cause its just better >:D
                best = chain;
        }
    }
    // hey man here you go i found hte best one ;)
    return best;
}

// PROVIDED FUNCTION?!?!?!?!!?!?!
struct monkey_action move_monkey(int field[][FIELD_WIDTH], void *monkey_state) {
    // center the monkey.
    int monkey_col = FIELD_WIDTH / 2;
    // Determine the monkey's current column by scanning it now
    for (int j = 0; j < FIELD_WIDTH; j++) 
    {
        if (field[FIELD_HEIGHT - 1][j] == MONKEY_VAL) 
        {
            monkey_col = j;
            // monkey located airstrike inbound
            break;
        }
    }

    // Collect treat events from every cell except the bottom row
    int max_events = FIELD_HEIGHT * FIELD_WIDTH;
    // allocate the memory thank you c this is a lot of fun
    Event* events = malloc(max_events * sizeof(Event));
    // tracks the amount of treates found
    int treat_count = 0;
    // we go over the rows
    for (int r = 0; r < FIELD_HEIGHT - 1; r++) 
    {
        // we go over the column per row
        for (int t = 0; t < FIELD_WIDTH; t++) 
        {   
            // if the current co ord contaions a treat
            if (field[r][t] == TREAT_VAL) 
            {
                // here i check how long till the treat row reachs the bottom
                events[treat_count].treat_time = FIELD_HEIGHT - 1 - r;
                // keep track of which column it is
                events[treat_count].treat_col = t;
                // increment the treat count
                treat_count++;
            }
        }
    }
    
    // this causes teh monkey to just stay still if no treats are there
    // otherwise he may leave and then we dont have a playable character and that is NO FUN
    if (treat_count == 0) 
    {
        // free the memory so that the computer doesnt start coughign and weezing
        free(events);
        // maket he action just move forward ( progres tiem and dont move LEFT OR RIGHT )
        struct monkey_action action = {MOVE_FWD, NULL};
        // return it :3c
        return action;
    }
    
    // i use qsort ("quick sort" okay yeah buddy ill be the judge of that )
    // i sort events in increasing order of arrival time
    qsort(events, treat_count, sizeof(Event), compare_event);

    // From the monkey's starting state (time 0, at monkey_col), find the first treat
    // that leads to the longest chain of reachable treats.
    int best_chain = 0;
    int best_index = -1;
    // this loops through each treat inside the array i made earlier
    for (int i = 0; i < treat_count; i++) 
    {
        // Check if the treat event is reachable from the monkey's current column.
        if (events[i].treat_time >= abs(events[i].treat_col - monkey_col)) 
        {
            // this creates a chain of moves ( the best one of course i settle for nothing but the best [i probably created the worst algorithm ever])
            // this checks the maximum chain length using later treat events
            int chain = 1 + best_chain_from(events, treat_count, i + 1, events[i].treat_time, events[i].treat_col);
            // if the best chain is less
            if (chain > best_chain) 
            {
                // best cahin becomes chain
                best_chain = chain;
                // move the index
                best_index = i;
            }
        }
    }
    
    // Determine target column: if a reachable treat was found, use its column.
    int target_col = (best_index != -1) ? events[best_index].treat_col : monkey_col;
    free(events);
    
    // here we control the monkey like a puppet on a string >:D
    struct monkey_action action;
    // if target is higher than position
    if (target_col > monkey_col)
    {
        // MOVE RIGHT NOW!!!!!!!
        action.move = MOVE_RIGHT;
    }
    // if the targeti s less than position
    else if (target_col < monkey_col)
    {
        // MOVE LEFT NOW!!!!!!!!!!!!!!!!!!!!!!
        action.move = MOVE_LEFT;
    }
    // oh damn we dont wanna move left or right :(
    else
    {
        // THATS OKAY WE MOVE FORWARD THE PASSAGE OF TIME DOESNT SCARE US
        action.move = MOVE_FWD;
    }
    action.state = NULL;
    return action;
}
