#include "next_level.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/scene_tree.hpp>

NextLevel::NextLevel() : transition_requested(false) {}
NextLevel::~NextLevel() {}

void NextLevel::_bind_methods() {
    godot::ClassDB::bind_method(
        godot::D_METHOD("_on_body_entered", "body"),
        &NextLevel::_on_body_entered
    );
    godot::ClassDB::bind_method(
        godot::D_METHOD("set_next_level_scene", "scene"),
        &NextLevel::set_next_level_scene
    );
    godot::ClassDB::bind_method(
        godot::D_METHOD("get_next_level_scene"),
        &NextLevel::get_next_level_scene
    );
    godot::ClassDB::add_property(
        "NextLevel",
        godot::PropertyInfo(
            godot::Variant::OBJECT,
            "next_level_scene",
            godot::PROPERTY_HINT_RESOURCE_TYPE,
            "PackedScene"
        ),
        "set_next_level_scene",
        "get_next_level_scene"
    );
}

void NextLevel::_ready() {
    if (godot::Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    connect("body_entered", godot::Callable(this, "_on_body_entered"));
}

void NextLevel::_on_body_entered(godot::Node2D *body) {
    if (transition_requested || !body || !body->is_in_group("player") || next_level_scene.is_null()) {
        return;
    }

    godot::SceneTree *scene_tree = get_tree();
    if (scene_tree) {
        transition_requested = true;
        scene_tree->call_deferred("change_scene_to_packed", next_level_scene);
    }
}

void NextLevel::set_next_level_scene(godot::Ref<godot::PackedScene> scene) {
    next_level_scene = scene;
}

godot::Ref<godot::PackedScene> NextLevel::get_next_level_scene() const {
    return next_level_scene;
}
