#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "args.h"

#define RECONANA_VERSION "0.0.0"
#define RECONANA_VERSION_DATE "2026 Dec 30"

#define ARGS_SIZE 4
enum {
	ARGS_HELP,
	ARGS_VERSION,
	ARGS_TRAIN,
	ARGS_FILE,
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
	args_check_arguments(ac, av);
	if (args[ARGS_HELP]) {
		printf("usage: %s -f [IMAGE]  # detects banana\n\t -h / --help  # to print this\n\t -V / --version  # to print the version\n\t -t / --train  # to train it on images\n", av[0]);
		return 0;
	}
	if (args[ARGS_VERSION]) {
		printf("RecoNana v%s %s\n", RECONANA_VERSION, RECONANA_VERSION_DATE);
		return 0;
	}
	if (!args[ARGS_FILE] && !args[ARGS_TRAIN]) {
		printf("Not enough arguments. See -h.\n");
		return 1;		
	} else {
		filename = (args[ARGS_FILE]) ? args[ARGS_FILE] : args[ARGS_TRAIN];
	}
	int w, h, c;
	unsigned char *img = stbi_load(filename, &w, &h, &c, 3);
	if (!img) {
		printf("Couldn't load %s: %s\n", filename, stbi_failure_reason());
		return 1;
	}
	for (int i = 0; i < sizeof(w_input_hidden) / sizeof(w_input_hidden[0]); i++) {
		w_input_hidden[i] = ((float)rand() / RAND_MAX - 0.5f) * 0.1f;
	}
	printf("array\n");
	for (int i = 0; i < sizeof(w_hidden_output) / sizeof(w_hidden_output[0]); i++) {
		w_hidden_output[i] = ((float)rand() / RAND_MAX - 0.5f) * 0.1f;
	}
	printf("array\n");
	stbi_image_free(img);
	return 0;
}
