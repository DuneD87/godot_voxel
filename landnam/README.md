# Rama mejoras-landnam

Voxel Tools 1.6 con cambios para el juego landnam (Godot 4.6-stable, Linux). Cada cambio es un commit
propio sobre `v1.6` con el porqué y lo medido en el mensaje; `git log v1.6..mejoras-landnam`.

Resumen:
- El instancer ya no descarga desde la GPU las transformadas de un bloque al darle colisión ni al
  cambiarle la malla por LOD (paradas de 6-13 ms por bloque al moverse).
- Presupuestos por fotograma que de verdad cortan: colisión del instancer tras cada bloque, colisión del
  terreno en trozos (`deferred_collision_min_lod`, `collision_build_budget_usec`) y retirada de bloques del
  instancer (`block_exit_budget_microseconds`). Por defecto todo se comporta como el original.
- Las instancias se generan después de las mallas del terreno (`TASK_PRIORITY_INSTANCES_BAND2`) y por
  distancia. Antes sus tareas no tenían prioridad propia, recibían la máxima y el terreno de alrededor
  esperaba a todas. Además, `ThreadedTaskRunner` coloca cada tarea nueva en su sitio de la cola: antes las
  nuevas se ejecutaban primero, sin mirar su prioridad, hasta la siguiente ordenación (200 ms). Las tareas
  de un bloque que sale se cancelan, y guardar un bloque con capas aún sin generar ya no las guarda vacías.
- `VoxelInstancer.get_instance_transforms_in_sphere()`, `get_instances_revision()`, `get_statistics()`;
  `VoxelLodTerrain.shadow_casting_max_lod` y contadores acumulados en `get_statistics()`.
- `VoxelLodTerrain.lod_hysteresis` (streaming por cajas): ir y volver sobre el borde de un bloque ya no
  descarga y vuelve a mallar una franja de bloques cada vez. Por defecto 0, como el original.
- `VoxelInstanceLibraryMultiMeshItem.mesh_lod_range_from_bounds` (unidades de vóxel). Con un valor
  positivo, los ratios de malla multiplican este alcance y se mide desde el punto de la caja del
  bloque más próximo a la cámara. Permite conservar los bloques de árboles hasta el final del
  fundido por instancia sin dibujar todos los bloques de una esfera ampliada en media diagonal.
  Con 0 se mantienen la distancia al centro y el alcance del LOD del terreno.
- `VoxelInstanceGenerator.set_precompiled_noise_graph(graph)` permite compartir el grafo ya
  compilado de otro generador. El grafo debe seguir intacto desde la compilación. Asignar
  `noise_graph` de la forma habitual sigue compilándolo. En landnam el programa de densidad
  se comparte entre bandas y variantes durante una carga del planeta, sin volver a procesar
  las imágenes de relieve, ríos, caminos y poblados.
- `VoxelInstanceGenerator.EMIT_FROM_SURFACE_LATTICE` (`lattice_seed`, `lattice_radius`): posiciones de una
  rejilla fija con ruido sobre una esfera-cubo alrededor del origen del instancer, no de la malla de cada
  bloque, y aleatorios por punto (filtros, giro, escala). Items en distintas bandas de LOD con la misma
  semilla y densidad comparten los rayos. Con ajuste al SDF se muestrea la altura sobre ese rayo antes
  de filtrar por ruido y se estima la pendiente en el SDF con cuatro muestras. Hay que mantener el
  paso radial `2 × search_distance / (sample_count − 1)` entre bandas. En landnam son 4 m y el
  filtro de claros es el mismo en las tres. En la ladera de cave_test_02, entre 285 y 325 m,
  pasaron de 93/606 a 0/570 los árboles de la banda 4 sin pareja de la misma semilla a 3 m en la 5.
  El trabajo adicional de muestreo se hace al generar bloques. Los bloques guardados pueden conservar
  las posiciones anteriores.

`patches/godot/` lleva lo que hace falta cambiar en el propio Godot (hoy, que Jolt construya también las
formas desactivadas al añadirlas). `build.sh` clona Godot si no está, aplica los parches, enlaza este
módulo como `modules/voxel` y compila; sin argumentos, el editor. Las plantillas de exportación necesitan
los mismos cambios: `landnam/build.sh template_release template_debug`.

Para traer cambios de Zylann: `git fetch upstream` y rebasar la rama sobre la versión nueva; los parches
de Godot hay que comprobarlos contra la versión de Godot que se use.
