#include "src/pipeline/pipeline_step/pipeline_step_serialization/PipelineStepSerialization.h"
#include "src/pipeline/Pipeline.h"


PipelineStepSerialization::PipelineStepSerialization(
    const size_t serializationIndex, const size_t modelIndex,
    const size_t axis) {
    this->serializationIndex = serializationIndex;
    this->modelIndex = modelIndex;
    this->axis = axis;
}

void PipelineStepSerialization::execute(Pipeline& pipeline) const {
    pipeline.save(this->serializationIndex, this->modelIndex, this->axis);
}

PipelineStepType PipelineStepSerialization::getType() const {
    return PipelineStepType::PipelineStepSerialization;
}

PipelineStepBase* PipelineStepSerialization::clone() const {
    return new PipelineStepSerialization(*this);
}
