#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "args.h"

#define RECONANA_VERSION "1.0.0"
#define RECONANA_VERSION_DATE "2026 Dec 30"

#define ARGS_SIZE 7
enum {
	ARGS_HELP,
	ARGS_VERSION,
	ARGS_TRAIN,
	ARGS_FILE,
	ARGS_TRUE,
	ARGS_FALSE,
	ARGS_MODEL,
};

#define INPUT_COUNT (128 * 128 * 3)
#define HIDDEN_LAYER_NEURON_COUNT 128
#define OUTPUT_COUNT 1

float sigmoid(float x) { return 1.0f / (1.0f + expf(-x)); }

float l_input[INPUT_COUNT];
float w_input_hidden[INPUT_COUNT * HIDDEN_LAYER_NEURON_COUNT];
float b_hidden[HIDDEN_LAYER_NEURON_COUNT];
float l_hidden[HIDDEN_LAYER_NEURON_COUNT];
float w_hidden_output[HIDDEN_LAYER_NEURON_COUNT * OUTPUT_COUNT];
float b_output;
float l_output;

int main(int ac, char **av) {
	srand(time(NULL));
	char *args[ARGS_SIZE] = {NULL};
	char *filename;
	if (ac < 2) {
		printf("Not enough arguments. See -h.\n");
		return 1;
	} 
	args_add_argument("-h", "--help", &args[ARGS_HELP], 0);
	args_add_argument("-V", "--version", &args[ARGS_VERSION], 0);
	args_add_argument("-t", "--train", &args[ARGS_TRAIN], 1);
	args_add_argument("-f", "--file", &args[ARGS_FILE], 1);
	args_add_argument("-1", "--true", &args[ARGS_TRUE], 0);
	args_add_argument("-0", "--false", &args[ARGS_FALSE], 0);
	args_add_argument("-m", "--model", &args[ARGS_MODEL], 1);
	args_check_arguments(ac, av);
	if (args[ARGS_HELP]) {
		printf("usage: %s -f [IMAGE] -m [MODEL]  # detects banana\n\t -h / --help  # to print this\n\t -V / --version  # to print the version\n\t -t / --train  # to train it on images\n\t -1 / --true, -0 / --false  # to tell the program if its the object or not (needed for training)\n\t -m / --model  # saves output (needed for both -f and -t)\n", av[0]);
		return 0;
	}
	if (args[ARGS_VERSION]) {
		printf("RecoNana v%s %s\n", RECONANA_VERSION, RECONANA_VERSION_DATE);
		return 0;
	}
	if ((!args[ARGS_FILE] && !args[ARGS_TRAIN]) || !args[ARGS_MODEL]) {
		printf("Not enough arguments. See -h.\n");
		return 1;		
	} else {
		if (args[ARGS_TRAIN]) {
			if (!args[ARGS_TRUE] == !args[ARGS_FALSE]) {
				printf("Not enough arguments. See -h.\n");
				return 1;
			}
		}
		filename = (args[ARGS_FILE]) ? args[ARGS_FILE] : args[ARGS_TRAIN];
	}
	int w, h, c;
	unsigned char *img = stbi_load(filename, &w, &h, &c, 3);
	if (!img) {
		printf("Couldn't load %s: %s\n", filename, stbi_failure_reason());
		return 1;
	}
	if (w != 128 || h != 128) {
		printf("Image must be 128x128.\n");
		return 1;
	}
	for (int i = 0; i < INPUT_COUNT; i++) {
		l_input[i] = img[i] / 255.0f;
	}	
	FILE *model = fopen(args[ARGS_MODEL], "rb");
	if (model) {
		fread(w_input_hidden, sizeof(w_input_hidden), 1, model);
		fread(b_hidden, sizeof(b_hidden), 1, model);
		fread(w_hidden_output, sizeof(w_hidden_output), 1, model);
		fread(&b_output, sizeof(b_output), 1, model);
		fclose(model);
	} else {
		for (int i = 0; i < sizeof(w_input_hidden) / sizeof(w_input_hidden[0]); i++) {
			w_input_hidden[i] = ((float)rand() / RAND_MAX - 0.5f) * 0.1f;
		}
		for (int i = 0; i < sizeof(w_hidden_output) / sizeof(w_hidden_output[0]); i++) {
			w_hidden_output[i] = ((float)rand() / RAND_MAX - 0.5f) * 0.1f;
		}
	}
	for (int j = 0; j < HIDDEN_LAYER_NEURON_COUNT; j++) {
		float sum = b_hidden[j];
		for (int i = 0; i < INPUT_COUNT; i++) sum += l_input[i] * w_input_hidden[i * HIDDEN_LAYER_NEURON_COUNT + j];
		l_hidden[j] = sigmoid(sum);
	}
	float sum = b_output;
	for (int j = 0; j < HIDDEN_LAYER_NEURON_COUNT; j++) sum += l_hidden[j] * w_hidden_output[j];
	l_output = sigmoid(sum);
	stbi_image_free(img);
	int is_banana = l_output > 0.5f;
	printf("%s\n", is_banana ? "true" : "false");
	if (args[ARGS_TRAIN]) {
		float target = args[ARGS_TRUE] ? 1.0f : 0.0f;
		float error = l_output - target;
		float lr = 0.01f;
		float d_out = error * l_output * (1.0f - l_output);
		for (int j = 0; j < HIDDEN_LAYER_NEURON_COUNT; j++) {
			float d_h = d_out * w_hidden_output[j] * l_hidden[j] * (1.0f - l_hidden[j]);
			for (int i = 0; i < INPUT_COUNT; i++) w_input_hidden[i * HIDDEN_LAYER_NEURON_COUNT + j] -= lr * d_h * l_input[i];
			b_hidden[j] -= lr * d_h;
		}
		for (int j = 0; j < HIDDEN_LAYER_NEURON_COUNT; j++) w_hidden_output[j] -= lr * d_out * l_hidden[j];
		b_output -= lr * d_out;
		model = fopen(args[ARGS_MODEL], "wb");
		fwrite(w_input_hidden, sizeof(w_input_hidden), 1, model);
		fwrite(b_hidden, sizeof(b_hidden), 1, model);
		fwrite(w_hidden_output, sizeof(w_hidden_output), 1, model);
		fwrite(&b_output, sizeof(b_output), 1, model);
		fclose(model);
	} 
	return is_banana;
}
