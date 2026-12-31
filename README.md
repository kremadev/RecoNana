<p align="center">
	<img src="assets/logo.svg" alt="RecoNana" width="420">
</p>

<p align="center">
	A tiny neural network in C that looks at an image and decides: banana, or not banana.
</p>

---

RecoNana is a from-scratch feedforward neural network written in plain C, with
no PyTorch, no TensorFlow, and no math library beyond `libm`. It takes a
128x128 RGB image, runs it through one hidden layer, and spits out a single
number: how banana it thinks you are.

The whole thing fits in one `main.c`.

## The network

<p align="center">
	<img src="assets/network.svg" alt="network architecture" width="620">
</p>

49,152 inputs (128 x 128 x 3) fully connected to 128 hidden neurons, then down
to a single output. Every neuron is squashed through a sigmoid. That's
6,291,456 weights in the first layer and 128 in the second.

## Building

```sh
make
```

You'll need a C compiler and `libm`. Image loading is handled by the bundled
[stb_image](https://github.com/nothings/stb), so there's nothing else to install.

## Usage

Classify a single image (must be exactly 128x128):

```sh
./reconana -m banana.model -f banana.png
```

The exit code is the answer, `1` for banana and `0` for not banana:

```sh
./reconana -m banana.model -f banana.png; echo $?
```

Train on an image, telling it whether that image *is* the thing:

```sh
./reconana -m banana.model -t banana.png -1   # this is a banana
./reconana -m banana.model -t couch.png   -0   # this is not
```

If the model file doesn't exist yet, training starts from random weights and
creates it. Loop it over a folder to actually train.

### Options

| Flag | Long | What it does |
|------|------|--------------|
| `-f` | `--file`    | Image to classify |
| `-t` | `--train`   | Image to train on (needs `-1` or `-0`) |
| `-m` | `--model`   | Model file to load/save |
| `-1` | `--true`    | The training image IS the thing |
| `-0` | `--false`   | The training image is NOT the thing |
| `-V` | `--version` | Print the version |
| `-h` | `--help`    | Print usage |

## How it works

Every pixel becomes an input. Those feed a hidden layer of 128 neurons, each
squashed through a sigmoid, which feed the single output neuron. Training nudges
the weights via backpropagation until banana images push the output toward 1 and
everything else toward 0.

## What it actually learned (and what it didn't)

You can pull the weights straight out of a trained `.model` file and look at
them. The results are honest about this being a toy.

The 6.29 million input→hidden weights barely moved from where `rand()` first put
them. They're still a tight bell curve sitting almost entirely inside the
±0.05 random-init range:

<p align="center">
	<img src="assets/input.svg" alt="input weight distribution" width="620">
</p>

Meanwhile the 128 hidden→output weights trained hard, spreading out to ±1.2:

<p align="center">
	<img src="assets/output.svg" alt="output weight distribution" width="620">
</p>

In other words: the first layer stayed basically random, and the little output
layer did all the learning on top of it. That's why it leans on crude signals
like "is the whole image yellow" instead of shape, and why it'll happily call a
bright yellow bedsheet a banana. One hidden layer, a small learning rate, and
sigmoids starving the first-layer gradients will do that.

## Not just bananas

Nothing about the network is actually banana-specific. Point it at two sets of
images of your own, one of the thing you want and one of everything else, and
it'll learn to tell those apart instead. Bananas are just the default mascot.

## License

[MPL 2.0](LICENSE).
