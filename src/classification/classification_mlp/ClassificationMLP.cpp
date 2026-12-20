#include <cmath>
#include <stdexcept>
#include <utility>

#include "src/classification/classification_mlp/ClassificationMLP.h"


void ClassificationMLP::initialize(std::mt19937& generator) {
    // collecting the sizes of the input, hidden and output layers
    MyVector<size_t> layerSizes(this->hiddenLayerSizes.getSize() + 2);
    layerSizes.pushBack(this->countOfFeatures);
    for (size_t l = 0; l < this->hiddenLayerSizes.getSize(); l++) {
        layerSizes.pushBack(this->hiddenLayerSizes[l]);
    }
    layerSizes.pushBack(this->countOfClasses);

    const size_t countOfLayers = layerSizes.getSize() - 1;
    MyVector<MyMatrix<double>> weights(countOfLayers);
    MyVector<MyVector<double>> biases(countOfLayers);

    for (size_t l = 0; l < countOfLayers; l++) {
        const size_t countOfInputs = layerSizes[l];
        const size_t countOfOutputs = layerSizes[l + 1];
        // using the he uniform limit sqrt(6 / fan-in) which suits relu layers
        const double limit = std::sqrt(6.0 / (double)countOfInputs);

        MyMatrix<double> layerWeights(countOfOutputs, countOfInputs);
        MyVector<double> layerBiases(countOfOutputs);
        for (size_t i = 0; i < countOfOutputs; i++) {
            for (size_t j = 0; j < countOfInputs; j++) {
                // scaling a uniform number in [0, 1] to [-limit, limit]
                const double uniform =
                    (double)generator() / (double)std::mt19937::max();
                layerWeights(i, j) = (2 * uniform - 1) * limit;
            }
            layerBiases.pushBack(0);
        }

        weights.pushBack(std::move(layerWeights));
        biases.pushBack(std::move(layerBiases));
    }

    this->weights = std::move(weights);
    this->biases = std::move(biases);
}

MyVector<MyVector<double>> ClassificationMLP::forward(
    const MyVector<double>& input) const {
    const size_t countOfLayers = this->weights.getSize();
    // keeping the activations of every layer because backpropagation needs them
    MyVector<MyVector<double>> activations(countOfLayers + 1);
    activations.pushBack(input);

    for (size_t l = 0; l < countOfLayers; l++) {
        const MyMatrix<double>& layerWeights = this->weights[l];
        const MyVector<double>& layerBiases = this->biases[l];
        const MyVector<double>& previous = activations[l];
        const bool isOutputLayer = l + 1 == countOfLayers;

        MyVector<double> current(layerWeights.getCountOfRows());
        for (size_t i = 0; i < layerWeights.getCountOfRows(); i++) {
            const MyVector<double>& neuronWeights = layerWeights[i];
            double value = layerBiases[i];
            for (size_t j = 0; j < layerWeights.getCountOfCols(); j++) {
                value += neuronWeights[j] * previous[j];
            }
            // applying relu on the hidden layers only
            if (!isOutputLayer && value < 0) {
                value = 0;
            }
            current.pushBack(value);
        }

        // turning the output scores into probabilities
        if (isOutputLayer) {
            this->softmax(current);
        }
        activations.pushBack(std::move(current));
    }

    return activations;
}

void ClassificationMLP::backward(
    const MyVector<MyVector<double>>& activations, const size_t label,
    MyVector<MyMatrix<double>>& weightGradients,
    MyVector<MyVector<double>>& biasGradients) const {
    const size_t countOfLayers = this->weights.getSize();
    // starting from probability minus one-hot label as the output delta
    MyVector<double> delta = activations[countOfLayers];
    delta[label] -= 1;

    for (size_t l = countOfLayers; l > 0; l--) {
        const size_t layer = l - 1;
        const MyMatrix<double>& layerWeights = this->weights[layer];
        MyMatrix<double>& layerGradients = weightGradients[layer];
        const MyVector<double>& previous = activations[layer];
        const size_t countOfOutputs = layerWeights.getCountOfRows();
        const size_t countOfInputs = layerWeights.getCountOfCols();

        // accumulating the gradients of this layer from its delta and inputs
        for (size_t i = 0; i < countOfOutputs; i++) {
            biasGradients[layer][i] += delta[i];
            for (size_t j = 0; j < countOfInputs; j++) {
                layerGradients(i, j) += delta[i] * previous[j];
            }
        }

        // stopping at the first layer because the input needs no delta
        if (layer == 0) {
            break;
        }

        // propagating the delta back through the weights and relu derivative
        MyVector<double> previousDelta(countOfInputs);
        for (size_t j = 0; j < countOfInputs; j++) {
            double value = 0;
            if (previous[j] > 0) {
                for (size_t i = 0; i < countOfOutputs; i++) {
                    value += layerWeights[i][j] * delta[i];
                }
            }
            previousDelta.pushBack(value);
        }
        delta = std::move(previousDelta);
    }
}

void ClassificationMLP::clearGradients(
    MyVector<MyMatrix<double>>& weightGradients,
    MyVector<MyVector<double>>& biasGradients) const {
    for (size_t l = 0; l < weightGradients.getSize(); l++) {
        MyMatrix<double>& layerGradients = weightGradients[l];
        for (size_t i = 0; i < layerGradients.getCountOfRows(); i++) {
            biasGradients[l][i] = 0;
            for (size_t j = 0; j < layerGradients.getCountOfCols(); j++) {
                layerGradients(i, j) = 0;
            }
        }
    }
}

void ClassificationMLP::softmax(MyVector<double>& scores) const {
    // finding the max score to subtract it and keep exp from overflowing
    double maxScore = scores[0];
    for (size_t c = 1; c < scores.getSize(); c++) {
        if (scores[c] > maxScore) {
            maxScore = scores[c];
        }
    }

    double sum = 0;
    for (size_t c = 0; c < scores.getSize(); c++) {
        scores[c] = std::exp(scores[c] - maxScore);
        sum += scores[c];
    }

    for (size_t c = 0; c < scores.getSize(); c++) {
        scores[c] /= sum;
    }
}

void ClassificationMLP::shuffle(MyVector<size_t>& indices,
    std::mt19937& generator) const {
    // shuffling with fisher-yates so the order depends only on the seed
    for (size_t i = indices.getSize(); i > 1; i--) {
        const size_t j = generator() % i;
        std::swap(indices[i - 1], indices[j]);
    }
}

ClassificationMLP::ClassificationMLP(const MyVector<size_t>& hiddenLayerSizes,
    const double learningRate, const size_t countOfEpochs,
    const size_t batchSize, const double regularization,
    const unsigned int seed) {
    if (hiddenLayerSizes.isEmpty()) {
        throw std::invalid_argument("MLP must have at least one hidden layer");
    }

    for (size_t l = 0; l < hiddenLayerSizes.getSize(); l++) {
        if (hiddenLayerSizes[l] == 0) {
            throw std::invalid_argument(
                "Hidden layer size must be greater than zero");
        }
    }

    if (learningRate <= 0) {
        throw std::invalid_argument("Learning rate must be greater than zero");
    }

    if (countOfEpochs == 0) {
        throw std::invalid_argument(
            "Count of epochs must be greater than zero");
    }

    if (batchSize == 0) {
        throw std::invalid_argument("Batch size must be greater than zero");
    }

    if (regularization < 0) {
        throw std::invalid_argument("Regularization must be non-negative");
    }

    this->hiddenLayerSizes = hiddenLayerSizes;
    this->learningRate = learningRate;
    this->countOfEpochs = countOfEpochs;
    this->batchSize = batchSize;
    this->regularization = regularization;
    this->seed = seed;
}

void ClassificationMLP::fit(const MyMatrix<double>& inputs,
    const MyVector<size_t>& labels) {
    const size_t countOfRows = inputs.getCountOfRows();
    this->countOfClasses = this->countClasses(labels);
    this->countOfFeatures = inputs.getCountOfCols();

    // seeding the generator so initialization and shuffling are deterministic
    std::mt19937 generator(this->seed);
    this->initialize(generator);

    // copying the parameters to get gradient buffers of the same shapes
    MyVector<MyMatrix<double>> weightGradients = this->weights;
    MyVector<MyVector<double>> biasGradients = this->biases;
    const size_t countOfLayers = this->weights.getSize();

    MyVector<size_t> indices(countOfRows);
    for (size_t i = 0; i < countOfRows; i++) {
        indices.pushBack(i);
    }

    for (size_t epoch = 0; epoch < this->countOfEpochs; epoch++) {
        this->shuffle(indices, generator);

        // walking over the shuffled rows one mini-batch at a time
        for (size_t start = 0; start < countOfRows; start += this->batchSize) {
            // cutting the last batch short when the rows run out
            const size_t end = countOfRows - start > this->batchSize
                ? start + this->batchSize
                : countOfRows;

            this->clearGradients(weightGradients, biasGradients);
            // accumulating the gradients of every row in the batch
            for (size_t i = start; i < end; i++) {
                const MyVector<MyVector<double>> activations =
                    this->forward(inputs[indices[i]]);
                this->backward(activations, labels[indices[i]],
                    weightGradients, biasGradients);
            }

            // averaging the gradients and adding l2 only to the weights
            const double countOfBatchRows = (double)(end - start);
            for (size_t l = 0; l < countOfLayers; l++) {
                MyMatrix<double>& layerWeights = this->weights[l];
                const MyMatrix<double>& layerGradients = weightGradients[l];
                for (size_t i = 0; i < layerWeights.getCountOfRows(); i++) {
                    this->biases[l][i] -= this->learningRate
                        * biasGradients[l][i] / countOfBatchRows;

                    for (size_t j = 0; j < layerWeights.getCountOfCols(); j++) {
                        const double gradient =
                            layerGradients(i, j) / countOfBatchRows
                            + this->regularization * layerWeights(i, j);
                        layerWeights(i, j) -= this->learningRate * gradient;
                    }
                }
            }
        }
    }
}

size_t ClassificationMLP::predict(const MyVector<double>& input) const {
    if (this->countOfClasses == 0) {
        throw std::runtime_error("Model is not trained");
    }

    if (input.getSize() != this->countOfFeatures) {
        throw std::invalid_argument(
            "Input size does not match count of features");
    }

    const MyVector<MyVector<double>> activations = this->forward(input);
    const MyVector<double>& probabilities =
        activations[this->weights.getSize()];

    size_t result = 0;
    for (size_t c = 1; c < this->countOfClasses; c++) {
        if (probabilities[c] > probabilities[result]) {
            result = c;
        }
    }

    return result;
}

ClassificationType ClassificationMLP::getType() const {
    return ClassificationType::ClassificationMLP;
}

ClassificationBase* ClassificationMLP::clone() const {
    return new ClassificationMLP(*this);
}
