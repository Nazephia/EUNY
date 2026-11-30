#include "pause_menu.h"

#include <godot_cpp/classes/input_event_key.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/viewport.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include "music_manager.h"

PauseMenu::PauseMenu() : pause_layer(nullptr), resume_button(nullptr), pause_resume_audio(nullptr) {}
PauseMenu::~PauseMenu() {}

void PauseMenu::_bind_methods() {
    godot::ClassDB::bind_method(godot::D_METHOD("_resume_game"), &PauseMenu::_resume_game);
    godot::ClassDB::bind_method(godot::D_METHOD("_restart_level"), &PauseMenu::_restart_level);
    godot::ClassDB::bind_method(godot::D_METHOD("_quit_game"), &PauseMenu::_quit_game);
}

void PauseMenu::_ready() {
    set_process_mode(godot::Node::PROCESS_MODE_ALWAYS);

    pause_layer = godot::Object::cast_to<godot::CanvasLayer>(get_node_or_null("CanvasLayer"));
    pause_resume_audio = godot::Object::cast_to<godot::AudioStreamPlayer>(get_node_or_null("PauseResumeAudio"));
    resume_button = godot::Object::cast_to<godot::Button>(
        get_node_or_null("CanvasLayer/MarginContainer/VBoxContainer/Jugar")
    );
    godot::Button *restart_button = godot::Object::cast_to<godot::Button>(
        get_node_or_null("CanvasLayer/MarginContainer/VBoxContainer/Reiniciar")
    );
    godot::Button *quit_button = godot::Object::cast_to<godot::Button>(
        get_node_or_null("CanvasLayer/MarginContainer/VBoxContainer/Salir")
    );

    if (!pause_layer || !resume_button || !restart_button || !quit_button) {
        godot::UtilityFunctions::push_error("PauseMenu requires CanvasLayer and Jugar, Reiniciar, and Salir buttons.");
        return;
    }

    pause_layer->hide();
    resume_button->connect("pressed", godot::Callable(this, "_resume_game"));
    restart_button->connect("pressed", godot::Callable(this, "_restart_level"));
    quit_button->connect("pressed", godot::Callable(this, "_quit_game"));
}

void PauseMenu::_input(const godot::Ref<godot::InputEvent> &event) {
    if (pause_layer == nullptr || event.is_null()) {
        return;
    }

    godot::Node *current_scene = get_tree()->get_current_scene();
    if (current_scene && current_scene->get_scene_file_path() == "res://scenes/GUI/main_scene.tscn") {
        return;
    }

    godot::Ref<godot::InputEventKey> key_event = event;
    if (key_event.is_null() || key_event->get_keycode() != godot::KEY_ESCAPE ||
            !key_event->is_pressed() || key_event->is_echo()) {
        return;
    }

    const bool opening = !pause_layer->is_visible();
    pause_layer->set_visible(opening);
    get_tree()->set_pause(opening);

    if (opening) {
        resume_button->grab_focus();
    }
    if (pause_resume_audio) {
        pause_resume_audio->stop();
        pause_resume_audio->play();
    }
    get_viewport()->set_input_as_handled();
}

void PauseMenu::_resume_game() {
    if (pause_resume_audio) {
        pause_resume_audio->stop();
        pause_resume_audio->play();
    }
    pause_layer->hide();
    get_tree()->set_pause(false);
}

void PauseMenu::_restart_level() {
    pause_layer->hide();
    get_tree()->set_pause(false);
    get_tree()->reload_current_scene();
}

void PauseMenu::_quit_game() {
    godot::SceneTree *scene_tree = get_tree();
    if (!scene_tree) {
        godot::UtilityFunctions::push_error("PauseMenu has no SceneTree while returning to the main menu.");
        return;
    }

    scene_tree->set_pause(false);
    pause_layer->hide();

    godot::Node *music_manager_node = scene_tree->get_root()->get_node_or_null("MusicManager");
    MusicManager *manager = godot::Object::cast_to<MusicManager>(music_manager_node);
    const godot::Error error = scene_tree->change_scene_to_file("res://scenes/GUI/main_scene.tscn");
    if (error != godot::OK) {
        godot::UtilityFunctions::push_error("PauseMenu could not return to main_scene.tscn.");
        return;
    }
    if (manager) {
        manager->stop_level_music();
    }
}
