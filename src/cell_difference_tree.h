#pragma once
#include <iostream>
using namespace std;
struct cell_difference_node{ // left is less than to the x value before it , if above to the right (EQUAL IS A SPECIAL CASE)
    

    int behaviour_routine_id; 
	int behaviour_state; 
	bool grounded;
    int x=0;
    int y=0;
    cell_difference_node * left=nullptr;
    cell_difference_node * right=nullptr;
};

cell_difference_node * cell_diff_add_node( cell_difference_node ** head, int Px, int Py, int Pbehaviour_routine_id, int Pbehaviour_state, bool Pgrounded);
void cell_diff_clear( cell_difference_node *head);