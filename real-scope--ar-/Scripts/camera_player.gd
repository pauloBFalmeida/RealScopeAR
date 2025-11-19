extends Camera3D

@export var view_vertical := Vector2 (-40.0, 40.0)
@export var view_horizontal := Vector2 (-30.0, 17.0)

@export var view_sensitivity := 0.002 # radians per pixel

var _vertical := 0.0
var _horizontal := 0.0

var _view_follow_cursor := true

func _ready() -> void:
	Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)

func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed("ui_cancel"):
		_view_follow_cursor = not _view_follow_cursor
		Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED if _view_follow_cursor else Input.MOUSE_MODE_VISIBLE)
		get_viewport().set_input_as_handled()
	
	if (not _view_follow_cursor): return
	
	if event is InputEventMouseMotion:
		var _yaw = _horizontal
		var min_yaw = view_horizontal.x
		var max_yaw = view_horizontal.y
		
		var _pitch = _vertical
		var min_pitch = view_vertical.x
		var max_pitch = view_vertical.y
		var sensitivity = view_sensitivity
		
		_yaw   -= event.relative.x * sensitivity
		_pitch -= event.relative.y * sensitivity
		_pitch  = clamp(_pitch, deg_to_rad(min_pitch), deg_to_rad(max_pitch))
		_yaw    = clamp(_yaw,   deg_to_rad(min_yaw),   deg_to_rad(max_yaw))
		rotation_degrees.x = rad_to_deg(_pitch)
		rotation_degrees.y = rad_to_deg(_yaw)
		
		_horizontal = _yaw
		_vertical = _pitch
		
		
		#_horizontal -= event.relative.x * view_sensitivity
		#_vertical   -= event.relative.y * view_sensitivity
		#_vertical    = clamp(_vertical,   deg_to_rad(view_vertical.x),   deg_to_rad(view_vertical.y))
		#_horizontal = clamp(_horizontal,   deg_to_rad(view_horizontal.x),   deg_to_rad(view_horizontal.y))
		#rotation_degrees.x = rad_to_deg(_horizontal)
		#rotation_degrees.y = rad_to_deg(_vertical)
