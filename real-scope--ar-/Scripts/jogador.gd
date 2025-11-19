extends Node3D

@export var camera : Camera3D

func _process(delta: float) -> void:
	if (Input.is_key_pressed(KEY_A)):
		camera.position.x += 0.1
	if (Input.is_key_pressed(KEY_D)):
		camera.position.x -= 0.1
