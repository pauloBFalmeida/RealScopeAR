extends Node3D

@export var camera : Camera3D

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	pass # Replace with function body.


# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	if (Input.is_key_pressed(KEY_A)):
		camera.position.x += 0.1
	if (Input.is_key_pressed(KEY_D)):
		camera.position.x -= 0.1
