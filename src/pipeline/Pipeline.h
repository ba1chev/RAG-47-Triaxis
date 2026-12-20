#pragma once

#include <cstddef>
#include <cstdint>
#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/utils/my_heterogeneous_vector/MyHeterogeneousVector.hpp"
#include "src/deserialization/DeserializationBase.h"
#include "src/serialization/SerializationBase.h"
#include "src/feature/FeatureBase.h"
#include "src/classification/ClassificationBase.h"
#include "src/metric/MetricBase.h"
#include "src/pipeline/PipelineDataType.h"
#include "src/pipeline/pipeline_step/PipelineStepBase.h"


class Pipeline {
private:
    MyHeterogeneousVector<PipelineStepBase> pipelineSteps;
    MyHeterogeneousVector<DeserializationBase> deserializations;
    MyHeterogeneousVector<FeatureBase> features;
    MyHeterogeneousVector<ClassificationBase> classifications;
    MyHeterogeneousVector<MetricBase> metrics;
    MyHeterogeneousVector<SerializationBase> serializations;

    MyVector<MyString> trainQuestions;
    MyVector<size_t> trainLabels;
    MyVector<MyString> testQuestions;
    MyVector<size_t> testLabels;
    MyHeterogeneousVector<ClassificationBase> models;
    MyMatrix<size_t> predictions;

    MyVector<MyString> decodeQuestions(const MyVector<uint8_t>& data) const;
    MyVector<size_t> decodeLabels(const MyVector<uint8_t>& data) const;
    MyVector<uint8_t> encodePredictions(const size_t modelIndex) const;
    void printResults(const MyMatrix<double>& results) const;

public:
    Pipeline();
    void execute();

    void addMetric(MetricBase* metric);
    void addFeature(FeatureBase* feature);
    void addSerialization(SerializationBase* serialization);
    void addPipelineStep(PipelineStepBase* pipelineStep);
    void addDeserialization(DeserializationBase* deserialization);
    void addClassification(ClassificationBase* classification);

    void load(const size_t deserializationIndex, PipelineDataType target);
    void train();
    void test();
    void save(const size_t serializationIndex, const size_t modelIndex);
};
