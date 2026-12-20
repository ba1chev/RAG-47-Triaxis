#include "src/pipeline/pipeline_step/pipeline_step_testing/PipelineStepTesting.h"
#include "src/pipeline/Pipeline.h"


void PipelineStepTesting::execute(Pipeline& pipeline) const {
    pipeline.test();
}

PipelineStepType PipelineStepTesting::getType() const {
    return PipelineStepType::PipelineStepTesting;
}

PipelineStepBase* PipelineStepTesting::clone() const {
    return new PipelineStepTesting(*this);
}
