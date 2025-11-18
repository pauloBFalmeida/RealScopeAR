extends Window

@onready var _MainWindow: Window = get_parent().get_window()

func _ready():
  world_2d = _MainWindow.world_2d
