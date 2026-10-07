extends TileMapLayer
class_name fluid_container
var gravity_vector = Vector2(0,1)
var left_vector = Vector2(-1,0)
var right_vector =Vector2(1,0)
var up_vector = Vector2(0,-1)
var width = 0
var height = 0
var water_coords: PackedVector2Array
var liquids_coords: Array
var below_tile_data_buffer: TileData
var tile_data_buffer : TileData# prevent redundant function calls
var left_tile_buffer: TileData
var right_tile_buffer: TileData
var process_ticks_per_sec = 140
var ticks = 0
var water_new_cells_buffer: Array
func _ready():
	var rectangle = get_used_rect()
	width = rectangle.size.x
	height = rectangle.size.y
	
	water_coords =get_used_cells_by_id(0,Vector2(0,0))
	liquids_coords.append(water_coords)
	#Initially all liquids will use the full state meaning we can just search for them this way

func _physics_process(delta: float) -> void:
	for water_cell in water_coords:
		#falling check
		tile_data_buffer= get_cell_tile_data(water_cell)
		below_tile_data_buffer=get_cell_tile_data(water_cell+gravity_vector)
		if below_tile_data_buffer:
			if not below_tile_data_buffer.get_custom_data_by_layer_id(2):
				set_cell(water_cell+gravity_vector,0,Vector2(0,0))
				water_new_cells_buffer.append(water_cell+gravity_vector)
				erase_cell(water_cell)
				water_coords.erase(water_cell)
			else: # grounded. Spread out 
				tile_data_buffer.set_custom_data_by_layer_id(2,true)
				#checking if the tile should be able to spread out,  2 conditions 
				# if the cell below is the floor
				if below_tile_data_buffer.get_custom_data_by_layer_id(0)==0:
					#checking right
					right_tile_buffer=get_cell_tile_data(water_cell+right_vector)
					if right_tile_buffer: # empty cell case
						pass
					
				#or if the cell diagonally below this one is full when it is exposed to the air 
				
				#checking LR cells, if water value next is less than its value, fill spread out
				#Below, if water value below is not the max then dont move and fill the bottom, only if the top is not full 
					
					
				#Left
				
					
		else: # 
			set_cell(water_cell+gravity_vector,0,Vector2(0,0))
			water_new_cells_buffer.append(water_cell+gravity_vector)
			erase_cell(water_cell)
			water_coords.erase(water_cell)
			
	for new_cell in water_new_cells_buffer:
		water_coords.append(new_cell)
	water_new_cells_buffer.clear()
func create_water_cell(coordinates:Vector2,fill_value: int):
	set_cell(coordinates,0,Vector2(7-fill_value,0),0)
	water_new_cells_buffer.append(coordinates)
func subtract_from_top(cell_coords): # reduces a liquid amount from the water cell above this 
	var above_cell_buffer = get_cell_tile_data(cell_coords)
	if above_cell_buffer:
		if above_cell_buffer.get_cell_tile_data.floor
	else: # if already at top
		#new value
		var fluid_amount = above_cell_buffer.get_custom_data_by_layer_id(1)

		above_cell_buffer.set_custom_data_by_layer_id(1, fluid_amount-1)
		if (fluid_amount-1)==0:
			water_coords.erase(cell_coords)
			erase_cell(cell_coords)
		else:
			set_cell(Vector2i(cell_coords.x, cell_coords.y),0,Vector2i( 7-(fluid_amount-1),0)   )
			
