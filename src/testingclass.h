#pragma once

#include "godot_cpp/classes/ref_counted.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/classes/tile_map_layer.hpp"
using namespace godot;

class testingclass : public TileMapLayer {
	GDCLASS(testingclass, TileMapLayer)

protected:
	static void _bind_methods();

public:
	testingclass() = default;
	~testingclass() override = default;

	void print_type(const Variant &p_variant) const;
};
