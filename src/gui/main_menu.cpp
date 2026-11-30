#include "main_menu.h"

#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/scene_tree_timer.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include "music_manager.h"

MainMenu::MainMenu() : play_button(nullptr), accept_audio(nullptr), characters{nullptr, nullptr, nullptr} {}
MainMenu::~MainMenu() {}

void MainMenu::_bind_methods() {
    godot::ClassDB::bind_method(godot::D_METHOD("_play_game"), &MainMenu::_play_game);
    godot::ClassDB::bind_method(godot::D_METHOD("_change_to_level"), &MainMenu::_change_to_level);
    godot::ClassDB::bind_method(godot::D_METHOD("_quit_game"), &MainMenu::_quit_game);
}

void MainMenu::_ready() {
    accept_audio = godot::Object::cast_to<godot::AudioStreamPlayer>(get_node_or_null("AcceptAudio"));
    play_button = godot::Object::cast_to<godot::Button>(
        get_node_or_null("MarginContainer/VBoxContainer/Play")
    );
    godot::Button *quit_button = godot::Object::cast_to<godot::Button>(
        get_node_or_null("MarginContainer/VBoxContainer/Quit")
    );
    characters[0] = godot::Object::cast_to<godot::AnimatedSprite2D>(
        get_node_or_null("MarginContainer/AnimatedSprite2D")
    );
    characters[1] = godot::Object::cast_to<godot::AnimatedSprite2D>(
        get_node_or_null("MarginContainer/AnimatedSprite2D2")
    );
    characters[2] = godot::Object::cast_to<godot::AnimatedSprite2D>(
        get_node_or_null("MarginContainer/AnimatedSprite2D3")
    );

    if (!play_button || !quit_button || !characters[0] || !characters[1] || !characters[2]) {
        godot::UtilityFunctions::push_error(
            "MainMenu requires Play and Quit buttons and all three AnimatedSprite2D characters."
        );
        return;
    }

    play_button->connect("pressed", godot::Callable(this, "_play_game"));
    quit_button->connect("pressed", godot::Callable(this, "_quit_game"));
    play_button->grab_focus();

    for (godot::AnimatedSprite2D *character : characters) {
        character->play("default");
    }
}

void MainMenu::_play_game() {
    if (accept_audio) {
        accept_audio->stop();
        accept_audio->play();
    }
    godot::Ref<godot::SceneTreeTimer> timer = get_tree()->create_timer(0.25);
    timer->connect("timeout", godot::Callable(this, "_change_to_level"));
}

void MainMenu::_change_to_level() {
    godot::SceneTree *scene_tree = get_tree();
    if (!scene_tree) {
        godot::UtilityFunctions::push_error("MainMenu has no SceneTree while loading level1.tscn.");
        return;
    }

    godot::Node *music_manager_node = scene_tree->get_root()->get_node_or_null("MusicManager");
    MusicManager *manager = godot::Object::cast_to<MusicManager>(music_manager_node);
    const godot::Error error = scene_tree->change_scene_to_file("res://scenes/levels/level1.tscn");
    if (error != godot::OK) {
        godot::UtilityFunctions::push_error("MainMenu could not load level1.tscn.");
        return;
    }
    if (manager) {
        manager->play_level_music();
    }
}

void MainMenu::_quit_game() {
    get_tree()->quit();
}
