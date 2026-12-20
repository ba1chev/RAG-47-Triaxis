#include "src/pipeline/Pipeline.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>


Pipeline::Pipeline() = default;

MyVector<MyString> Pipeline::decodeQuestions(
    const MyVector<uint8_t>& data) const {
    const uint8_t newLine = '\n';

    MyVector<MyString> questions;
    MyVector<char> question;
    for (size_t i = 0; i < data.getSize(); i++) {
        if (data[i] == 0) {
            throw std::runtime_error("Question data contains a zero byte");
        }

        if (data[i] != newLine) {
            question.pushBack((char)data[i]);
        }

        const bool isLast = i + 1 == data.getSize();
        if ((data[i] == newLine || isLast) && !question.isEmpty()) {
            question.pushBack('\0');
            questions.pushBack(MyString(question.getData()));
            question.clear();
        }
    }

    return questions;
}

MyVector<size_t> Pipeline::decodeLabels(const MyVector<uint8_t>& data) const {
    MyVector<size_t> labels(data.getSize());
    for (size_t i = 0; i < data.getSize(); i++) {
        labels.pushBack(data[i]);
    }

    return labels;
}

MyVector<uint8_t> Pipeline::encodePredictions(const size_t modelIndex) const {
    if (modelIndex >= this->predictions.getCountOfRows()) {
        throw std::out_of_range("Pipeline model index out of range");
    }

    const size_t countOfPredictions = this->predictions.getCountOfCols();
    MyVector<uint8_t> data(countOfPredictions);
    for (size_t j = 0; j < countOfPredictions; j++) {
        const size_t prediction = this->predictions(modelIndex, j);
        if (prediction > UINT8_MAX) {
            throw std::runtime_error("Prediction does not fit in a byte");
        }
        data.pushBack((uint8_t)prediction);
    }

    return data;
}

void Pipeline::printResults(const MyMatrix<double>& results) const {
    const size_t countOfClassifications = this->classifications.getSize();

    std::cout << std::setw(6) << "model" << std::setw(9) << "feature"
        << std::setw(16) << "classification";
    for (size_t m = 0; m < this->metrics.getSize(); m++) {
        std::cout << std::setw(10) << "metric " << m;
    }
    std::cout << '\n';

    std::cout << std::fixed << std::setprecision(4);
    for (size_t i = 0; i < results.getCountOfRows(); i++) {
        std::cout << std::setw(6) << i
            << std::setw(9) << i / countOfClassifications
            << std::setw(16) << i % countOfClassifications;
        for (size_t m = 0; m < results.getCountOfCols(); m++) {
            std::cout << std::setw(11) << results(i, m);
        }
        std::cout << '\n';
    }
    std::cout << std::defaultfloat;
}

void Pipeline::execute() {
    for (size_t i = 0; i < this->pipelineSteps.getSize(); i++) {
        this->pipelineSteps[i].execute(*this);
    }
}

void Pipeline::addMetric(MetricBase* metric) {
    this->metrics.pushBack(metric);
}

void Pipeline::addFeature(FeatureBase* feature) {
    this->features.pushBack(feature);
}

void Pipeline::addSerialization(SerializationBase* serialization) {
    this->serializations.pushBack(serialization);
}

void Pipeline::addPipelineStep(PipelineStepBase* pipelineStep) {
    this->pipelineSteps.pushBack(pipelineStep);
}

void Pipeline::addDeserialization(DeserializationBase* deserialization) {
    this->deserializations.pushBack(deserialization);
}

void Pipeline::addClassification(ClassificationBase* classification) {
    this->classifications.pushBack(classification);
}

void Pipeline::load(const size_t deserializationIndex,
    PipelineDataType target) {
    const MyVector<uint8_t> data =
        this->deserializations[deserializationIndex].deserialize();

    switch (target) {
        case PipelineDataType::PipelineDataTrainQuestions: {
            this->trainQuestions = this->decodeQuestions(data);
            return;
        }
        case PipelineDataType::PipelineDataTrainLabels: {
            this->trainLabels = this->decodeLabels(data);
            return;
        }
        case PipelineDataType::PipelineDataTestQuestions: {
            this->testQuestions = this->decodeQuestions(data);
            return;
        }
        case PipelineDataType::PipelineDataTestLabels: {
            this->testLabels = this->decodeLabels(data);
            return;
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}

void Pipeline::train() {
    if (this->features.isEmpty() || this->classifications.isEmpty()) {
        throw std::runtime_error(
            "Pipeline needs at least one feature and one classification");
    }

    MyHeterogeneousVector<ClassificationBase> newModels;
    for (size_t f = 0; f < this->features.getSize(); f++) {
        this->features[f].fit(this->trainQuestions);
        const MyMatrix<double> inputs =
            this->features[f].transformAll(this->trainQuestions);

        for (size_t c = 0; c < this->classifications.getSize(); c++) {
            newModels.pushBack(this->classifications[c]);
            newModels[newModels.getSize() - 1].train(inputs, this->trainLabels);
        }
    }

    this->models = std::move(newModels);
    this->predictions = MyMatrix<size_t>();
}

void Pipeline::test() {
    if (this->models.isEmpty()) {
        throw std::runtime_error("Pipeline is not trained");
    }

    if (this->metrics.isEmpty()) {
        throw std::runtime_error("Pipeline needs at least one metric");
    }

    const size_t countOfClassifications = this->classifications.getSize();
    MyMatrix<size_t> newPredictions(this->models.getSize(),
        this->testQuestions.getSize());
    MyMatrix<double> results(this->models.getSize(), this->metrics.getSize());
    for (size_t f = 0; f < this->features.getSize(); f++) {
        const MyMatrix<double> inputs =
            this->features[f].transformAll(this->testQuestions);

        for (size_t c = 0; c < countOfClassifications; c++) {
            const size_t modelIndex = f * countOfClassifications + c;
            const MyVector<size_t> modelPredictions =
                this->models[modelIndex].predictAll(inputs);

            for (size_t j = 0; j < modelPredictions.getSize(); j++) {
                newPredictions(modelIndex, j) = modelPredictions[j];
            }

            for (size_t m = 0; m < this->metrics.getSize(); m++) {
                results(modelIndex, m) =
                    this->metrics[m].compute(modelPredictions, this->testLabels);
            }
        }
    }

    this->predictions = std::move(newPredictions);
    this->printResults(results);
}

void Pipeline::save(const size_t serializationIndex,
    const size_t modelIndex) {
    SerializationBase& serialization =
        this->serializations[serializationIndex];
    serialization.setData(this->encodePredictions(modelIndex));
    serialization.serialize();
}
