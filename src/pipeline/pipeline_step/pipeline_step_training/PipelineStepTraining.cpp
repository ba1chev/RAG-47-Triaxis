#include "src/pipeline/pipeline_step/pipeline_step_training/PipelineStepTraining.h"
#include "src/pipeline/Pipeline.h"


void PipelineStepTraining::execute(Pipeline& pipeline) const {
    pipeline.train();
}

PipelineStepType PipelineStepTraining::getType() const {
    return PipelineStepType::PipelineStepTraining;
}

PipelineStepBase* PipelineStepTraining::clone() const {
    return new PipelineStepTraining(*this);
}
