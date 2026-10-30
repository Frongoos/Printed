#pragma once

#include "godot_cpp/classes/ref_counted.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/classes/tile_map_layer.hpp"
#include "godot_cpp/classes/tile_data.hpp"
#include <godot_cpp/core/class_db.hpp>
#include <vector>
#include <array>
#include "cell_coord_linked_list.h"
#include "cell_difference_tree.h"
using namespace godot;
using namespace std;
struct cell_data{
	int behaviour_routine_id; // type of cell
	int behaviour_state; // duh
	bool grounded; // duh
};


struct cell_grid_coord{
	int x;
	int y;
};

class level_tile_map : public TileMapLayer {
	GDCLASS(level_tile_map, TileMapLayer)

protected:
	static void _bind_methods();

public:
	
	enum behaviour_ids{
		empty_cell=0,
		wall=1,
		water=2,
	};


	vector<vector<cell_data>> tile_grid_cell_data; //along the corridor and up the stairs lol 
	Vector2i atlas_water_cell_coords; // What coordinate on the atlas does the editor water cell correspond to
	cell_grid_coord down_vector;
	cell_grid_coord up_vector;
	cell_grid_coord left_vector;
	cell_grid_coord right_vector;

	level_tile_map();
	~level_tile_map() override = default;




	// Lists of fluid cells coords
	cell_coord_node * water_cell_coords_head;
	cell_coord_node * water_cell_coords_tail;
	bool is_water_cell_list_empty;

	//MISC
	cell_difference_node * cell_diff_header;
	int fluid_max_x_value = 7;
	int setup_tile_grid_cell_data();
	int water_cell_tick();
	int update();
	int update_util(cell_difference_node * cell_diff_node);
};
