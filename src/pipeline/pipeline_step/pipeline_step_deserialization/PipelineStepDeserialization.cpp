#include "src/pipeline/pipeline_step/pipeline_step_deserialization/PipelineStepDeserialization.h"
#include "src/pipeline/Pipeline.h"


PipelineStepDeserialization::PipelineStepDeserialization(
    const size_t deserializationIndex, PipelineDataType target) {
    this->deserializationIndex = deserializationIndex;
    this->target = target;
}

void PipelineStepDeserialization::execute(Pipeline& pipeline) const {
    pipeline.load(this->deserializationIndex, this->target);
}

PipelineStepType PipelineStepDeserialization::getType() const {
    return PipelineStepType::PipelineStepDeserialization;
}

PipelineStepBase* PipelineStepDeserialization::clone() const {
    return new PipelineStepDeserialization(*this);
}
