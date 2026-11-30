#pragma once

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/audio_stream_player.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/core/class_db.hpp>

class PauseMenu : public godot::Control {
    GDCLASS(PauseMenu, godot::Control);

private:
    godot::CanvasLayer *pause_layer;
    godot::Button *resume_button;
    godot::AudioStreamPlayer *pause_resume_audio;

protected:
    static void _bind_methods();

public:
    PauseMenu();
    ~PauseMenu();

    void _ready() override;
    void _input(const godot::Ref<godot::InputEvent> &event) override;

    void _resume_game();
    void _restart_level();
    void _quit_game();
};
