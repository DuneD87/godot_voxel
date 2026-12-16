# Rama mejoras-landnam

Voxel Tools 1.6 con cambios para el juego landnam (Godot 4.6-stable, Linux). Cada cambio es un commit
propio sobre `v1.6` con el porqué y lo medido en el mensaje; `git log v1.6..mejoras-landnam`.

Resumen:
- El instancer ya no descarga desde la GPU las transformadas de un bloque al darle colisión ni al
  cambiarle la malla por LOD (paradas de 6-13 ms por bloque al moverse).
- Presupuestos por fotograma que de verdad cortan: colisión del instancer tras cada bloque, colisión del
  terreno en trozos (`deferred_collision_min_lod`, `collision_build_budget_usec`) y retirada de bloques del
  instancer (`block_exit_budget_microseconds`). Por defecto todo se comporta como el original.
- `VoxelInstancer.get_instance_transforms_in_sphere()`, `get_instances_revision()`, `get_statistics()`;
  `VoxelLodTerrain.shadow_casting_max_lod` y contadores acumulados en `get_statistics()`.
- `VoxelLodTerrain.lod_hysteresis` (streaming por cajas): ir y volver sobre el borde de un bloque ya no
  descarga y vuelve a mallar una franja de bloques cada vez. Por defecto 0, como el original.
- `VoxelInstanceGenerator.EMIT_FROM_SURFACE_LATTICE` (`lattice_seed`, `lattice_radius`): posiciones de una
  rejilla fija con ruido sobre una esfera-cubo alrededor del origen del instancer, no de la malla de cada
  bloque, y aleatorios por punto (filtros, giro, escala). Items en distintas bandas de LOD con la misma
  semilla y densidad generan los mismos árboles: en landnam los relevos de bandas a ~500 m y ~1,1 km
  cambiaban el 95 % de los árboles de sitio (ahora coincide el 99,5-100 %). ~20-30 µs por bloque y item
  frente a 5-10 µs de `EMIT_FROM_FACES`, en los hilos de generación.

`patches/godot/` lleva lo que hace falta cambiar en el propio Godot (hoy, que Jolt construya también las
formas desactivadas al añadirlas). `build.sh` clona Godot si no está, aplica los parches, enlaza este
módulo como `modules/voxel` y compila; sin argumentos, el editor. Las plantillas de exportación necesitan
los mismos cambios: `landnam/build.sh template_release template_debug`.

Para traer cambios de Zylann: `git fetch upstream` y rebasar la rama sobre la versión nueva; los parches
de Godot hay que comprobarlos contra la versión de Godot que se use.
