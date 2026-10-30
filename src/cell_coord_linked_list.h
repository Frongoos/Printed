#pragma once
#include <iostream>
//linked list with a tail pointer, c++ lists suck imo
struct cell_coord_node{
	int x;
	int y;
    cell_coord_node * next=nullptr;
};

cell_coord_node * cell_add_end( cell_coord_node **header, cell_coord_node **tail, int x, int y);
void cell_remove_head(cell_coord_node **header, cell_coord_node ** tail);
int cell_remove_node(cell_coord_node *previous_node, cell_coord_node ** tail);