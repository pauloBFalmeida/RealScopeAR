extends Node3D

@export var main_cam : Camera3D

func _process(_dt):
	# copy rotation only – position is whatever you set in the editor
	global_rotation = main_cam.global_rotation
