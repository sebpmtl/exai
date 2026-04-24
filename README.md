# Exai

**Exai** is a personal Pure Data external library for loading CSV data into memory and reading it at signal rate.

⚠️ This is an **experimental / unfinished personal project**.

---

## Overview

The library provides two objects:

* **`exai_heap`** — loads and stores CSV data in memory
* **`exai_pipe~`** — reads stored data at signal rate

The design separates **data storage** from **signal processing**, allowing multiple readers to access the same dataset.

---


## Typical Workflow

1. Create a heap:

```
[exai_heap dataset]
```

2. Load CSV data:

```
read file.csv
```

3. Create a pipe:

```
[exai_pipe~]
```

4. Link the heap:

```
link dataset
```

5. Select a row:

```
row 3
```

6. Use the signal output in your patch.

---

## Building

This project uses **pd-lib-builder**.

Build the externals:

```bash
compiledb make
```

Clean build files:

```bash
compiledb make clean
```

---

## Installation

After building, copy the compiled library into a Pure Data search path, for example:

```
~/Documents/Pd/externals/
```

or add the project directory in:

```
Pd → Preferences → Path
```

---

## Requirements

* Pure Data or Plugdata
* C compiler
* make
* pd-lib-builder

Development environment:

* clangd
* compiledb

Generated development files (`compile_commands.json`, `.cache/`) are ignored via `.gitignore`.

---

## Project Status

This is:

* a personal project
* experimental
* not feature complete
* subject to breaking changes

Expect instability and incomplete documentation.

---

## License

No license has been chosen yet.

Until a license is added, **all rights are reserved by the author**.

This repository is currently shared for learning, experimentation, and version control purposes only.

(A license may be added once the project stabilizes.)

---

## Author

Sébastien Paquet

---

