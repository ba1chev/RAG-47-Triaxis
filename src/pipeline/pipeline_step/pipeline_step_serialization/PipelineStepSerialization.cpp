#include "src/pipeline/pipeline_step/pipeline_step_serialization/PipelineStepSerialization.h"
#include "src/pipeline/Pipeline.h"


PipelineStepSerialization::PipelineStepSerialization(
    const size_t serializationIndex, const size_t modelIndex) {
    this->serializationIndex = serializationIndex;
    this->modelIndex = modelIndex;
}

void PipelineStepSerialization::execute(Pipeline& pipeline) const {
    pipeline.save(this->serializationIndex, this->modelIndex);
}

PipelineStepType PipelineStepSerialization::getType() const {
    return PipelineStepType::PipelineStepSerialization;
}

PipelineStepBase* PipelineStepSerialization::clone() const {
    return new PipelineStepSerialization(*this);
}
