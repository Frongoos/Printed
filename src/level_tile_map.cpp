#include "level_tile_map.h"

using namespace godot;
using namespace std;
level_tile_map::level_tile_map(){

	cell_difference_node * cell_diff_header=nullptr;
	water_cell_coords_head = nullptr;

	down_vector.x=0;
	down_vector.y=1;

	up_vector.x=0;
	up_vector.y=-1;

	left_vector.x=-1;
	left_vector.y=0;

	right_vector.x=1;
	right_vector.y=0;

	atlas_water_cell_coords= Vector2i(7,0);



}
void level_tile_map::_bind_methods(){
	godot::ClassDB::bind_method(D_METHOD("setup_tile_grid_cell_data"), &level_tile_map::setup_tile_grid_cell_data);
	godot::ClassDB::bind_method(D_METHOD("water_cell_tick"), &level_tile_map::water_cell_tick);
	godot::ClassDB::bind_method(D_METHOD("update"), &level_tile_map::update);


}
int level_tile_map::setup_tile_grid_cell_data(){
	//Defining what atlas co-ords correlate to what liquid 
	//setting size of tile_grid_data
	water_cell_coords_tail=water_cell_coords_head;
	Rect2i used_rect = get_used_rect();
	Vector2i size = used_rect.size;
	int width = size.x;
	int height = size.y;
	Vector2i origin = used_rect.position;
	tile_grid_cell_data.resize(width);
	// initialise empty array
	for (auto &grid_vector : tile_grid_cell_data){

		grid_vector.resize(height);
	}
	print_line(vformat("Height: %d", height));
	print_line(vformat("Width: %d", width));
	//mapping the tileset to the grid data

	if (origin.x <0 || origin.y <0){
		print_line(vformat("Error: Tilegrid not aligned at 0,0"));
		return -1;
	}
	print_line(vformat("Tile Grid aligned"));
	

	//iterating over every cell
	for (int x =0; x<width; x++){
		for (int y=0; y<height; y++){
				Vector2i cell_atlas_coord = get_cell_atlas_coords(Vector2i(x,y));
				if (cell_atlas_coord.x==-1 || cell_atlas_coord.y==-1){ //empty cell case
					tile_grid_cell_data[x][y].behaviour_routine_id=empty_cell;
					tile_grid_cell_data[x][y].grounded=true;
					tile_grid_cell_data[x][y].behaviour_state=0;
				}
				else{// water case
					if (cell_atlas_coord.x==atlas_water_cell_coords.x && cell_atlas_coord.y==atlas_water_cell_coords.y){
						tile_grid_cell_data[x][y].behaviour_routine_id=water;
						tile_grid_cell_data[x][y].grounded=true;
						tile_grid_cell_data[x][y].behaviour_state=fluid_max_x_value;
						//adding water cell to the linked list
						//first cell is added to the header node
						cell_add_end(&water_cell_coords_head,&water_cell_coords_tail,  x,  y);
					}
					else{ // wall case
						tile_grid_cell_data[x][y].behaviour_routine_id=wall;
						tile_grid_cell_data[x][y].grounded=true;
						tile_grid_cell_data[x][y].behaviour_state=0;
					}
				}
				
		}
	}


	
	cell_coord_node * current = water_cell_coords_head;
	while (current!=nullptr){
		print_line(vformat("Water cell at (%d , %d)", current->x, current->y));
		current=current->next;
	}

	return 0;
}

int level_tile_map::water_cell_tick(){ // WHY THE FUCK ARE YOU NOT COMPILLING 
	//start iterating over the list
	cell_coord_node * current = water_cell_coords_head;
	cell_coord_node * previous = current;
	cell_coord_node * temp = nullptr;
	bool first_cell = true;      //mehh
	bool removal_needed = false;
	while (current!=nullptr){
		 if (   tile_grid_cell_data[current->x][current->y].grounded == false){//falling creating a new cell downwards and removing self
			if ( tile_grid_cell_data[(current->x) + down_vector.x][(current->y)+down_vector.y].grounded==false  ){// free fall
				//removing self 
				cell_difference_node * removal = cell_diff_add_node(&cell_diff_header,current->x,current->y,empty_cell,0,false);
				removal_needed=true;
				cell_difference_node * addition = cell_diff_add_node(
					&cell_diff_header,
					current->x+down_vector.x,
					current->y+down_vector.y,
					water,
					tile_grid_cell_data[current->x][current->y].behaviour_state, 
					false);
					
			}
			else{
				tile_grid_cell_data[current->x][current->y].grounded=true;
			}
			
		 }

		 if (first_cell){
			if (removal_needed){
				current=current->next;
				previous=current;
				cell_remove_head(&water_cell_coords_head,&water_cell_coords_tail);
				removal_needed=false;

			}
			else{
				first_cell=false;
				current=current->next;

			}
		 }
		else{
			if (removal_needed){
				temp=current;
				current=current->next;
				cell_remove_node(previous,&water_cell_coords_tail);
				removal_needed=false;
				//previous stays the same
			}
			else{
				previous=current;
				current=current->next;
			}
		 }
	}

	return 0;
}

int level_tile_map::update(){ 
	update_util(cell_diff_header);
	cell_diff_clear(cell_diff_header);
	cell_diff_header=nullptr;
	return 0;
}

int level_tile_map::update_util(cell_difference_node * cell_diff_node){ // issue is calling the vector2i constructor with cpp ints, the ints need to be godot ints i think
	if (cell_diff_node==nullptr){
		return 0;
	}
	update_util(cell_diff_node->left);
	update_util(cell_diff_node->right);
	//updating part

	Vector2i new_cell_atlas_coord = Vector2i(-1,-1);
	int x=cell_diff_node->x;
	int y=cell_diff_node->y;
	Vector2i new_cell_coords = Vector2i(x,y); // see if this stops the vomit
	//will be replaced by an array 

	if (cell_diff_node->behaviour_routine_id==water){
		new_cell_atlas_coord = Vector2i(7,0);
		new_cell_atlas_coord.x+=  cell_diff_node->behaviour_state -fluid_max_x_value;
	}

	set_cell(                  
		Vector2i(x,y),
		0,
		new_cell_atlas_coord
	);
	tile_grid_cell_data[cell_diff_node->x][cell_diff_node->y].behaviour_routine_id=cell_diff_node->behaviour_routine_id;
	tile_grid_cell_data[cell_diff_node->x][cell_diff_node->y].behaviour_state=cell_diff_node->behaviour_state;
	tile_grid_cell_data[cell_diff_node->x][cell_diff_node->y].grounded=cell_diff_node->grounded;
	return 0;
	
}
