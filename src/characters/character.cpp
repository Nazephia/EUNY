#include "character.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/core/class_db.hpp>
#include "../states/state_machine.h"
#include "../states/states_character/idle_state.h"
#include "../states/states_character/walk_state.h"
#include "../states/states_character/jump_state.h"
#include "../traps/trap.h"

Character::Character(){
	speed = 200.0;
	jump_velocity = -320.0;
	gravity = godot::ProjectSettings::get_singleton()->get_setting("physics/2d/default_gravity");
	animated_sprite = nullptr;
	jump_audio = nullptr;
	hurt_audio = nullptr;
	state_machine = new StateMachine(this);
}

Character::~Character(){
	delete state_machine;
}

void Character::_ready(){
	animated_sprite = get_node<godot::AnimatedSprite2D>("AnimatedSprite2D");
	jump_audio = godot::Object::cast_to<godot::AudioStreamPlayer>(get_node_or_null("JumpAudio"));
	hurt_audio = godot::Object::cast_to<godot::AudioStreamPlayer>(get_node_or_null("HurtAudio"));
	state_machine->add_state("idle", new IdleState());
	state_machine->add_state("walk", new WalkState());
	state_machine->add_state("jump", new JumpState());
	state_machine->change_state("idle");
	
	spawn_position = get_global_position();

}


void Character::_bind_methods() {
	// _physics_process es un callback virtual del motor (Node).
	// No hace falta (ni se debe) hacer ClassDB::bind_method para él.
	// Aquí se vinculan los métodos propios que quieras exponer a GDScript.
	godot::ClassDB::bind_method(godot::D_METHOD("set_speed", "speed"), &Character::set_speed);
	godot::ClassDB::bind_method(godot::D_METHOD("get_speed"), &Character::get_speed);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::FLOAT, "speed"), "set_speed", "get_speed");

	godot::ClassDB::bind_method(godot::D_METHOD("set_jump_velocity", "jump_velocity"), &Character::set_jump_velocity);
    godot::ClassDB::bind_method(godot::D_METHOD("get_jump_velocity"), &Character::get_jump_velocity);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::FLOAT, "jump_velocity"), "set_jump_velocity", "get_jump_velocity");

	godot::ClassDB::bind_method(godot::D_METHOD("respawn"), &Character::respawn);
}


void Character::_physics_process(double delta) {
	if (godot::Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	godot::Vector2 velocity = get_velocity();
	if(!is_on_floor()){
		velocity.y += gravity * delta;
	}
	set_velocity(velocity);
	state_machine->update(delta);
	state_machine->physics_update(delta);

	if(get_global_position().y > 1000.0){
		respawn();
	}

	move_and_slide();
}

void Character::respawn(){
	play_hurt_sound();
	set_global_position(spawn_position);
	set_velocity(godot::Vector2(0,0));

	godot::TypedArray<Node> traps = get_tree()->get_nodes_in_group("traps");
		for(std::size_t i = 0; i < traps.size(); i++){
			Trap *trap = godot::Object::cast_to<Trap>(traps[i]);
			if(trap) trap->reset_trap();
		}
}

void Character::play_jump_sound() {
	if (jump_audio) {
		jump_audio->stop();
		jump_audio->play();
	}
}

void Character::play_hurt_sound() {
	if (hurt_audio) {
		hurt_audio->stop();
		hurt_audio->play();
	}
}

// Metodos Get y Set para las variables privadas
double Character::get_speed() const { return speed; }
void Character::set_speed(double p_speed) { speed = p_speed; }	

double Character::get_jump_velocity() const { return jump_velocity; }	
void Character::set_jump_velocity(double p_jump_velocity) { jump_velocity = p_jump_velocity; }

double Character::get_gravity() const { return gravity; }
StateMachine *Character::get_state_machine() const { return state_machine; }
godot::AnimatedSprite2D *Character::get_animated_sprite() const { return animated_sprite; }