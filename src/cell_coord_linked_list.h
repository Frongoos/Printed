#pragma once
#include <cstdlib>
//custom data structure for storing coordinates of fluid in the tilegrid, cus im soooo fucking coool
struct cell_coord_node{
	int x;
	int y;
    cell_coord_node * next = NULL;
};
struct cell_coord_header{
	int x;
	int y;
    cell_coord_node * next = NULL;
    cell_coord_node *last = NULL;
};

cell_coord_node * cell_add_end( cell_coord_header *header);

