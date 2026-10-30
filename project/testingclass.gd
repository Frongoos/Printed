extends level_tile_map
func _ready():
	setup_tile_grid_cell_data()
	
func _physics_process(delta: float) -> void:
	water_cell_tick()
	update()
