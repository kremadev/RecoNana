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

The network is deliberately small (49,152 inputs, 128 hidden, 1 output) and the
whole thing fits in one `main.c`.

## Building

```sh
make
```

You'll need a C compiler and `libm`. Image loading is handled by the bundled
[stb_image](https://github.com/nothings/stb), so there's nothing else to install.

## Usage

Classify a single image:

```sh
./reconana -f banana.png
```

The exit code is the answer, `1` for banana and `0` for not banana:

```sh
./reconana -f banana.png; echo $?
```

### Options

| Flag | Long | What it does |
|------|------|--------------|
| `-f` | `--file`    | Image to classify |
| `-t` | `--train`   | Folder of images to train on |
| `-V` | `--version` | Print the version |
| `-h` | `--help`    | Print usage |

## How it works

Every pixel becomes an input. Those feed a hidden layer of 128 neurons, each
squashed through a sigmoid, which feed the single output neuron. Training nudges
the weights until banana images push the output toward 1 and everything else
toward 0.

## Not just bananas

Nothing about the network is actually banana-specific. Point `-t` at two folders
of your own, one of the thing you want and one of everything else, and it'll
learn to tell those apart instead. Bananas are just the default mascot.

## License

[MPL 2.0](LICENSE).
