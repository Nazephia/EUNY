#pragma once

#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/audio_stream_player.hpp>
#include <godot_cpp/core/class_db.hpp>

class MainMenu : public godot::Control {
    GDCLASS(MainMenu, godot::Control);

private:
    godot::Button *play_button;
    godot::AudioStreamPlayer *accept_audio;
    godot::AnimatedSprite2D *characters[3];

protected:
    static void _bind_methods();

public:
    MainMenu();
    ~MainMenu();

    void _ready() override;
    void _play_game();
    void _change_to_level();
    void _quit_game();
};
