#include "music_manager.h"

#include <godot_cpp/classes/node.hpp>

void MusicManager::_bind_methods() {
	godot::ClassDB::bind_method(godot::D_METHOD("play_level_music"), &MusicManager::play_level_music);
	godot::ClassDB::bind_method(godot::D_METHOD("stop_level_music"), &MusicManager::stop_level_music);
}

void MusicManager::_ready() {
	set_process_mode(godot::Node::PROCESS_MODE_ALWAYS);
}

void MusicManager::play_level_music() {
	if (!is_playing()) {
		play();
	}
}

void MusicManager::stop_level_music() {
	stop();
}
