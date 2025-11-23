extends Camera3D

## limites verticais (x - baixo, y - cima)
@export var view_vertical := Vector2 (-14.0, 30.0)
## limites horizontais (x - direita, y - esquerda)
@export var view_horizontal := Vector2 (-25.0, 17.0)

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
		_horizontal -= event.relative.x * view_sensitivity
		_vertical   -= event.relative.y * view_sensitivity
		#					valor			minimo				maximo
		_horizontal = clamp(_horizontal, 	view_horizontal.x, 	view_horizontal.y)
		_vertical   = clamp(_vertical,   	view_vertical.x,   	view_vertical.y)
		
		rotation_degrees.x = _vertical
		rotation_degrees.y = _horizontal
