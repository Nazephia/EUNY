extends Control

@onready var resume_button: Button = $CanvasLayer/MarginContainer/VBoxContainer/Jugar
@onready var restart_button: Button = $CanvasLayer/MarginContainer/VBoxContainer/Reiniciar
@onready var quit_button: Button = $CanvasLayer/MarginContainer/VBoxContainer/Salir
@onready var pause_layer: CanvasLayer = $CanvasLayer


func _ready() -> void:
	process_mode = Node.PROCESS_MODE_ALWAYS
	pause_layer.hide()
	resume_button.pressed.connect(_resume_game)
	restart_button.pressed.connect(_restart_level)
	quit_button.pressed.connect(_quit_game)


func _input(event: InputEvent) -> void:
	if event is InputEventKey and event.keycode == KEY_ESCAPE and event.pressed and not event.is_echo():
		_toggle_pause()
		get_viewport().set_input_as_handled()


func _toggle_pause() -> void:
	var opening := not pause_layer.visible
	pause_layer.visible = opening
	get_tree().paused = opening

	if opening:
		resume_button.grab_focus()


func _resume_game() -> void:
	pause_layer.hide()
	get_tree().paused = false


func _restart_level() -> void:
	pause_layer.hide()
	get_tree().paused = false
	get_tree().reload_current_scene()


func _quit_game() -> void:
	get_tree().quit()
