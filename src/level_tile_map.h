#pragma once

#include "godot_cpp/classes/ref_counted.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/classes/tile_map_layer.hpp"
#include "godot_cpp/classes/tile_data.hpp"
#include <godot_cpp/core/class_db.hpp>
#include <vector>
#include "cell_coord_linked_list.h"
using namespace godot;
using namespace std;
struct cell_data{
	int behavour_routine_id; // type of cell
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
	bool is_water_cell_coords_list_empty;
	
	enum behaviour_ids{
		empty_cell=0,
		wall=1,
		water=2,
	};
	int test;
	vector<vector<cell_data>> tile_grid_cell_data; //along the corridor and up the stairs lol 
	Vector2i atlas_water_cell_coords; // What coordinate on the atlas does the editor water cell correspond to
	level_tile_map();
	~level_tile_map() override = default;
	int setup_tile_grid_cell_data();
	// Lists of fluid cells coords
	cell_coord_header water_cell_coords_list;

};
