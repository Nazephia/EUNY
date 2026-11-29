#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/core/class_db.hpp>

class NextLevel : public godot::Area2D {
    GDCLASS(NextLevel, Area2D);

private:
    godot::Ref<godot::PackedScene> next_level_scene;
    bool transition_requested;

protected:
    static void _bind_methods();

public:
    NextLevel();
    ~NextLevel();

    void _ready() override;
    void _on_body_entered(godot::Node2D *body);

    void set_next_level_scene(godot::Ref<godot::PackedScene> scene);
    godot::Ref<godot::PackedScene> get_next_level_scene() const;
};
