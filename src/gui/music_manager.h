#pragma once

#include <godot_cpp/classes/audio_stream_player.hpp>
#include <godot_cpp/core/class_db.hpp>

class MusicManager : public godot::AudioStreamPlayer {
	GDCLASS(MusicManager, godot::AudioStreamPlayer)

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void play_level_music();
	void stop_level_music();
};
