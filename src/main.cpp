#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>

#include "src/pipeline/Pipeline.h"
#include "src/pipeline/pipeline_step/pipeline_step_factory/PipelineStepFactory.h"
#include "src/deserialization/deserialization_factory/DeserializationFactory.h"
#include "src/feature/feature_factory/FeatureFactory.h"
#include "src/computation/computation_factory/ComputationFactory.h"
#include "src/metric/metric_factory/MetricFactory.h"
#include "src/serialization/serialization_factory/SerializationFactory.h"


int main(int argc, const char* argv[]) {
    // train and test questions with the three label axes
    // domain, type and dynamism
    const size_t countOfDataFiles = 8;
    const size_t countOfAxes = 3;

    // reading the config file and the computation type from the arguments
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0]
            << " <config file> <computation type>" << std::endl;
        return 1;
    }

    std::istringstream computationTypeStream(argv[2]);
    int computationTypeInt = 0;
    computationTypeStream >> computationTypeInt;
    if (!computationTypeStream || !computationTypeStream.eof()) {
        std::cerr << "Invalid computation type " << argv[2] << std::endl;
        return 1;
    }
    const ComputationType computationType =
        (ComputationType)computationTypeInt;

    // creating the pipeline
    Pipeline pipeline;

    // opening the config with the parameters of every component
    std::ifstream ifs(argv[1]);
    if (!ifs.is_open()) {
        std::cerr << "Cannot open config file " << argv[1] << std::endl;
        return 1;
    }

    // creating factories
    DeserializationFactoryBase* deserializationFactory = new DeserializationFactory();
    FeatureFactoryBase* featureFactory = new FeatureFactory();
    ComputationFactoryBase* computationFactory = new ComputationFactory();
    MetricFactoryBase* metricFactory = new MetricFactory();
    SerializationFactoryBase* serializationFactory = new SerializationFactory();
    PipelineStepFactoryBase* pipelineStepFactory = new PipelineStepFactory();

    int exitCode = 0;
    try {
        // registering the pipeline components
        // reading the questions and labels of train and test
        for (size_t i = 0; i < countOfDataFiles; i++) {
            pipeline.addDeserialization(deserializationFactory->create(
                DeserializationType::DeserializationFile, ifs
            ));
        }

        // turning questions into words, word pairs and structural features
        pipeline.addFeature(featureFactory->create(
            FeatureType::FeatureCombined, ifs
        ));

        // predicting the three axes with the chosen computation
        pipeline.addComputation(computationFactory->create(
            computationType, ifs
        ));

        // evaluating every axis with macro-F1 and accuracy
        pipeline.addMetric(metricFactory->create(
            MetricType::MetricF1Macro, ifs
        ));
        pipeline.addMetric(metricFactory->create(
            MetricType::MetricAccuracy, ifs
        ));

        // writing the predictions of every axis to a file
        for (size_t i = 0; i < countOfAxes; i++) {
            pipeline.addSerialization(serializationFactory->create(
                SerializationType::SerializationFile, ifs
            ));
        }

        // registering the pipeline steps
        // loading the data files
        for (size_t i = 0; i < countOfDataFiles; i++) {
            pipeline.addPipelineStep(pipelineStepFactory->create(
                PipelineStepType::PipelineStepDeserialization, ifs
            ));
        }

        // training the models and testing them
        pipeline.addPipelineStep(pipelineStepFactory->create(
            PipelineStepType::PipelineStepTraining, ifs
        ));
        pipeline.addPipelineStep(pipelineStepFactory->create(
            PipelineStepType::PipelineStepTesting, ifs
        ));

        // saving the predictions
        for (size_t i = 0; i < countOfAxes; i++) {
            pipeline.addPipelineStep(pipelineStepFactory->create(
                PipelineStepType::PipelineStepSerialization, ifs
            ));
        }

        // executing the pipeline
        pipeline.execute();
    } catch (const std::exception& error) {
        // reporting the error and still deleting the factories below
        std::cerr << "Error: " << error.what() << std::endl;
        exitCode = 1;
    }

    // deleting factories
    delete pipelineStepFactory;
    delete serializationFactory;
    delete metricFactory;
    delete computationFactory;
    delete featureFactory;
    delete deserializationFactory;

    return exitCode;
}
