extends Node3D

@export var cameraScope : Camera3D
@export var cameraWide : Camera3D

@onready var debug_sphere := $DebugSphere3D

func _process(_delta: float) -> void:
	if (Input.is_key_pressed(KEY_A)):
		cameraScope.position.x += 0.1
	if (Input.is_key_pressed(KEY_D)):
		cameraScope.position.x -= 0.1


func _input(event):
	if event is InputEventMouseButton:
		if event.button_index == MOUSE_BUTTON_LEFT and event.pressed:
			rayCast()

## distancia maxima que o raio percorre
@export_range(10, 5000.0) var ray_range := 1000

## mascara de colisao fisica do raio
@export_flags_3d_physics var ray_collision_mask := 1


func rayCast() -> void:
	# pega o mundo
	var space := get_world_3d().direct_space_state
	# origem e direcao
	var origem := cameraScope.global_position
	# onde a camera esta apontando * 100
	var direcao := -cameraScope.global_basis.z.normalized() * ray_range
	var destino := origem + direcao
	# cria os params do raio
	var query := PhysicsRayQueryParameters3D.create(origem, destino, ray_collision_mask)
	query.collide_with_bodies   = true   # corpos
	query.collide_with_areas    = true   # areas
	# query.exclude = []               # array de RIDs/objetos a ignorar
	
	# executa o raio
	var result := space.intersect_ray(query)
	
	# avalia se obteve resultado
	if result:
		var collider = result.collider
		var point    = result.position
		var normal   = result.normal

		print("Mira em: ", collider.name, " (", collider.get_class(), ")")
		print("  Ponto de colisão: ", point)
		print("  Normal: ", normal)
		
		debug_sphere.global_position = point
	else:
		print('nada')
