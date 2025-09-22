#include <stdint.h>
#include <stdio.h>

#define DEFAULT_DATASET_SIZE 20
#define DEFAULT_EPOCHS_SIZE 100

float learning_rate = 0.5;

typedef struct {
  float x1, x2;
  int8_t class;
} Point;

typedef struct {
  float w1;
  float w2;
  float w0;
} Neuron;

Neuron neuron;

void init_neuron() {
  neuron.w0 = 0;
  neuron.w1 = 0;
  neuron.w2 = 0;
}

void print_weights() {
  printf("\nw0: %f\nw1: %f\nw2: %f\n", neuron.w0, neuron.w1, neuron.w2);
}

int8_t guess_class(Point point) {
  float res = neuron.w0 + neuron.w1 * point.x1 + neuron.w2 * point.x2;
  if (res >= 0)
    return 1;

  return -1;
}

void guess_and_print_class(Point point) {
  int8_t class = guess_class(point);
  printf("class of point (%f, %f) is %d\n", point.x1, point.x2, class);
}

void learn(Point point) {
  float res = guess_class(point);
  if ((point.class == 1 && res >= 0) || (point.class == -1 && res < 0)) {
    return;
  }

  // print_weights(*neuron);

  neuron.w0 = neuron.w0 + learning_rate * point.class * 1;
  neuron.w1 = neuron.w1 + (learning_rate * point.class * point.x1);
  neuron.w2 = neuron.w2 + (learning_rate * point.class * point.x2);
  // print_weights(*neuron);
  learn(point);
}

int main() {
  init_neuron();
  Point points[DEFAULT_DATASET_SIZE] = {
      {0.1, 0.2, -1}, {0.5, 0.1, -1}, {0.3, 0.7, -1}, {0.8, 0.2, -1},
      {0.6, 0.4, -1}, {0.2, 0.8, -1}, {0.9, 0.5, -1}, {0.1, 0.9, -1},
      {0.4, 0.3, -1}, {1.1, 1.2, -1},

      {2.0, 2.1, 1},  {2.5, 2.0, 1},  {2.2, 2.7, 1},  {3.0, 2.5, 1},
      {2.7, 3.0, 1},  {3.2, 3.1, 1},  {2.1, 3.3, 1},  {3.3, 2.2, 1},
      {2.8, 2.9, 1},  {3.1, 2.6, 1}};

  int epochs = DEFAULT_EPOCHS_SIZE;

  for (int i = 0; i < epochs; i++) {
    for (int r = 0; r < DEFAULT_DATASET_SIZE; r++) {
      learn(points[r]);
    }
  }
  Point test_points[4] = {{0.0, 0.5}, {0.6, 0.9}, {2.5, 2.5}, {3.0, 3.2}};

  for (int r = 0; r < 4; r++) {
    guess_and_print_class(test_points[r]);
  }

  return 0;
}
