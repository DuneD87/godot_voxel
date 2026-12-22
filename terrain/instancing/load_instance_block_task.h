#ifndef VOXEL_LOAD_INSTANCE_BLOCK_TASK_H
#define VOXEL_LOAD_INSTANCE_BLOCK_TASK_H

#include "../../engine/priority_dependency.h"
#include "../../generators/voxel_generator.h"
#include "../../streams/voxel_stream.h"
#include "../../util/godot/core/array.h"
#include "../../util/math/vector3i.h"
#include "../../util/tasks/cancellation_token.h"
#include "../../util/tasks/threaded_task.h"
#include "instancer_task_output_queue.h"
#include "up_mode.h"
#include "voxel_instance_library.h"
#include <cstdint>
#include <memory>

namespace zylann::voxel {

struct InstancerQuickReloadingCache;

// Loads all instances of all layers of a specific LOD in a specific chunk
class LoadInstanceChunkTask : public IThreadedTask {
public:
	LoadInstanceChunkTask(
			std::shared_ptr<InstancerTaskOutputQueue> output_queue,
			Ref<VoxelStream> stream,
			Ref<VoxelGenerator> voxel_generator,
			std::shared_ptr<InstancerQuickReloadingCache> quick_reload_cache,
			Ref<VoxelInstanceLibrary> library,
			Array mesh_arrays,
			const int32_t vertex_range_end,
			const int32_t index_range_end,
			const Vector3i grid_position,
			const uint8_t lod_index,
			const uint8_t instance_block_size,
			const uint8_t data_block_size,
			const UpMode up_mode,
			const PriorityDependency priority_dependency,
			const TaskCancellationToken cancellation_token
	);

	const char *get_debug_name() const override {
		return "LoadInstanceChunk";
	}

	void run(ThreadedTaskContext &ctx) override;
	bool is_cancelled() override;

private:
	std::shared_ptr<InstancerTaskOutputQueue> _output_queue;
	Ref<VoxelStream> _stream;
	Ref<VoxelGenerator> _voxel_generator;
	std::shared_ptr<InstancerQuickReloadingCache> _quick_reload_cache;
	Ref<VoxelInstanceLibrary> _library;
	Array _mesh_arrays;
	const int32_t _vertex_range_end;
	const int32_t _index_range_end;
	Vector3i _render_grid_position;
	uint8_t _lod_index;
	uint8_t _instance_block_size;
	uint8_t _data_block_size;
	UpMode _up_mode;
	// For the generation tasks. This one only reads edited blocks and keeps the default priority.
	PriorityDependency _priority_dependency;
	TaskCancellationToken _cancellation_token;
};

} // namespace zylann::voxel

#endif // VOXEL_LOAD_INSTANCE_BLOCK_TASK_H
