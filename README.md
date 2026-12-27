# onnx

Run floating-point ONNX models from Blood with ONNX Runtime.

## Install

```sh
blood pkg add github:rvben/onnx.blood@v0.1.0 --name onnx --allow-ffi
```

This workspace uses Blood 0.0.23.

## Usage

The native bridge loads ONNX Runtime when you open a model. Install a compatible
shared library with C API version 16 or later. Set `Options.library` to an
explicit path or use the platform search with an empty string. The application
must allow FFI and provide `onnx.Native`. Use trusted models and libraries.

A session takes one float32 input and up to 64 float32 outputs. Rank is limited
to eight. Supply concrete dimensions for each call and reuse the result buffers.
Close the session exactly once. The example runs a 127-byte arithmetic graph
on the CPU from the `example` directory. The graph adds its input to itself
and also returns the original input. ONNX Runtime is installed separately.

Run `make check-api` with `ORT_INCLUDE` pointing to the directory containing
the installed C API and CoreML provider headers to verify the declarations.
The optional macOS detector comparison uses `ONNX_MODELS/rtmdet-tiny.onnx`
when `ONNX_MODELS` is set. No trained weights are distributed.

Run [the example](example/main.blood) with `make example`. Expected output

```text
double(-2.5) = -5
```

## Checks

`make check` runs type checking, lint, tests and the example. `make outside`
checks the current commit in a separate project. After a release, `make installed`
installs the tagged dependency in an empty package cache and checks its output.

## License

[MIT](LICENSE). See [NOTICE](NOTICE) for the ONNX Runtime declarations.
