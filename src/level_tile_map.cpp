#include "level_tile_map.h"

using namespace godot;
using namespace std;
level_tile_map::level_tile_map(){
	test=10;
	is_water_cell_coords_list_empty=true;
}
void level_tile_map::_bind_methods() {
	godot::ClassDB::bind_method(D_METHOD("setup_tile_grid_cell_data"), &level_tile_map::setup_tile_grid_cell_data);
}
int level_tile_map::setup_tile_grid_cell_data(){
	//Defining what atlas co-ords correlate to what liquid 
	atlas_water_cell_coords= Vector2i(0,0);

	//setting size of tile_grid_data
	int cell_num = 1;
	water_cell_coords_list.next=NULL;
	water_cell_coords_list.last=NULL;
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
	print_line(vformat("Tile Grid aligned, iterating..."));
	

	//iterating over every cell
	for (int x =0; x<width; x++){
		for (int y=0; y<height; y++){
				Vector2i cell_atlas_coord = get_cell_atlas_coords(Vector2i(x,y));
				if (cell_atlas_coord.x==-1 || cell_atlas_coord.y==-1){ //empty cell case
					tile_grid_cell_data[x][y].behavour_routine_id=empty_cell;
					tile_grid_cell_data[x][y].grounded=true;
					tile_grid_cell_data[x][y].behaviour_state=0;
				}
				else{// water case
					if (cell_atlas_coord.x==atlas_water_cell_coords.x && cell_atlas_coord.y==atlas_water_cell_coords.y){
						tile_grid_cell_data[x][y].behavour_routine_id=water;
						tile_grid_cell_data[x][y].grounded=true;
						tile_grid_cell_data[x][y].behaviour_state=0;
						//adding water cell to the linked list
						//first cell is added to the header node
						if (is_water_cell_coords_list_empty){
							water_cell_coords_list.x=x;
							water_cell_coords_list.y=y;
							is_water_cell_coords_list_empty=false;
						}
						else{
							cell_coord_node * new_water_cell = cell_add_end(&water_cell_coords_list);
							new_water_cell->x=x;
							new_water_cell->y=y;
						}
					}
					else{ // wall case
						tile_grid_cell_data[x][y].behavour_routine_id=wall;
						tile_grid_cell_data[x][y].grounded=true;
						tile_grid_cell_data[x][y].behaviour_state=0;
					}
				}
				
		}
	}
	print_line(vformat("%d",tile_grid_cell_data[1][0].behavour_routine_id));

	return 0;
}

