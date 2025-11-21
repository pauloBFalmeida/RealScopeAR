extends Camera3D

@export var view_vertical := Vector2 (-14.0, 30.0)
@export var view_horizontal := Vector2 (-30.0, 17.0)

@export var view_sensitivity := 0.02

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
		#var _yaw = _horizontal
		var min_horizontal = view_horizontal.x
		var max_horizontal = view_horizontal.y
		
		#var _pitch = _vertical
		var min_vertical = view_vertical.x
		var max_vertical = view_vertical.y
		#var sensitivity = view_sensitivity
		
		_horizontal -= event.relative.x * view_sensitivity
		_vertical   -= event.relative.y * view_sensitivity
		
		_horizontal = clamp(_horizontal, min_horizontal, max_horizontal)
		_vertical   = clamp(_vertical, min_vertical, max_vertical)
		
		#rotation_degrees.x = _pitch  # _vertical
		#rotation_degrees.y = _yaw    # _horizontal
		rotation_degrees.x = _vertical
		rotation_degrees.y = _horizontal
		
		#_horizontal = _yaw
		#_vertical = _pitch
		
		#print("min ", min_pitch, " vert ", _vertical)
		#print("min ", min_yaw, " horiz ", _horizontal)
		
		
		
		
		
		
		#_horizontal -= event.relative.x * view_sensitivity
		#_vertical   -= event.relative.y * view_sensitivity
		#_vertical    = clamp(_vertical,   deg_to_rad(view_vertical.x),   deg_to_rad(view_vertical.y))
		#_horizontal = clamp(_horizontal,   deg_to_rad(view_horizontal.x),   deg_to_rad(view_horizontal.y))
		#rotation_degrees.x = rad_to_deg(_horizontal)
		#rotation_degrees.y = rad_to_deg(_vertical)
