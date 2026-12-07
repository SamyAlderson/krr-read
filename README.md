# krr‑read

![GitHub release (latest by date)](https://img.shields.io/github/v/release/samyalderson/krr-read)  
![GitHub Workflow Status](https://img.shields.io/github/actions/workflow/status/samyalderson/krr-read/ci.yml?branch=main)  
![License](https://img.shields.io/github/license/samyalderson/krr-read)  
![npm version](https://img.shields.io/npm/v/krr-read)  
![Stars](https://img.shields.io/github/stars/samyalderson/krr-read?style=social)

> **krr‑read** – A lightweight, high‑performance library for reading and processing KRR (Key‑Response‑Record) files. It provides a clean API, extensive documentation, and ready‑to‑use examples that make integration effortless.

---

## Table of Contents

- [Features](#features)
- [Installation](#installation)
- [Quick Start](#quick-start)
- [Usage](#usage)
  - [Reading a file](#reading-a-file)
  - [Streaming mode](#streaming-mode)
  - [Custom parsers](#custom-parsers)
- [Architecture Overview](#architecture-overview)
- [Testing](#testing)
- [Contributing](#contributing)
- [License](#license)
- [Contact & Support](#contact--support)

---

## Features

- **Improved documentation** – Comprehensive API reference, guides, and FAQ.
- **Better examples** – Ready‑to‑run snippets covering common scenarios.
- **Clear usage** – Intuitive, chainable API with TypeScript typings.
- **Streaming support** – Process massive KRR files without loading them fully into memory.
- **Extensible parser** – Plug‑in custom field parsers or validators.
- **Zero‑dependency core** – Only optional utilities pull in external packages.

---

## Installation

### npm / yarn

```bash
# npm
npm install krr-read

# yarn
yarn add krr-read
```

### pnpm

```bash
pnpm add krr-read
```

### From source

```bash
git clone https://github.com/samyalderson/krr-read.git
cd krr-read
npm install
npm run build
```

> The library is published as an ES module (ESM) and also provides a CommonJS entry point for legacy environments.

---

## Quick Start

```ts
import { KrrReader } from 'krr-read';

(async () => {
  const reader = new KrrReader('samples/example.krr');
  const records = await reader.readAll();

  console.log('First record:', records[0]);
})();
```

Run the example directly:

```bash
node examples/basic.js
```

---

## Usage

### Reading a file

```ts
import { KrrReader } from 'krr-read';

const reader = new KrrReader('path/to/file.krr');

reader.readAll()
  .then(records => {
    records.forEach(r => console.log(r.key, r.response));
  })
  .catch(err => console.error('Failed to read KRR file:', err));
```

### Streaming mode

For large files you can stream records one‑by‑one:

```ts
import { KrrReader } from 'krr-read';

const reader = new KrrReader('big-data.krr');

for await (const record of reader.stream()) {
  // Process each record as it arrives
  console.log(record);
}
```

### Custom parsers

If your KRR files contain non‑standard fields you can inject a custom parser:

```ts
import { KrrReader, type FieldParser } from 'krr-read';

const dateParser: FieldParser<Date> = (raw) => new Date(raw);

const reader = new KrrReader('custom.krr', {
  parsers: {
    timestamp: dateParser,
  },
});

const records = await reader.readAll();
console.log(records[0].timestamp instanceof Date); // true
```

---

## Architecture Overview

```
krr-read/
├─ src/
│  ├─ core/
│  │   ├─ KrrReader.ts      # Main entry point, orchestrates file handling
│  │   ├─ Record.ts         # Record model + validation utilities
│  │   └─ StreamEngine.ts   # Implements async iterator for streaming
│  ├─ parsers/
│  │   ├─ defaultParsers.ts # Built‑in parsers (string, number, boolean, …)
│  │   └─ index.ts
│  ├─ utils/
│  │   ├─ fileHelpers.ts    # Buffering, line detection, charset handling
│  │   └─ logger.ts
│  └─ index.ts              # Public API export
├─ test/
│  ├─ unit/
│  └─ integration/
├─ examples/
│  ├─ basic.js
│  └─ streaming.js
├─ docs/
│  └─ API.md
├─ package.json
└─ tsconfig.json
```

- **Core** – Handles file I/O, record construction, and error propagation.
- **Parsers** – A registry of field‑specific parsers; extensible via the `parsers` option.
- **StreamEngine** – Implements an async generator that yields `Record` objects while keeping memory usage constant.
- **Utilities** – Small helpers for logging, charset detection, and safe buffering.

The library is written in TypeScript, compiled to both ESM (`.mjs`) and CJS (`.cjs`) targets, ensuring compatibility across Node.js versions 14+.

---

## Testing

```bash
# Run unit + integration tests
npm test

# Watch mode (useful during development)
npm run test:watch

# Code coverage report
npm run test:coverage
```

The test suite uses **Jest** with TypeScript support and includes fixtures for various KRR edge cases (empty lines, malformed records, large files).

---

## Contributing

We welcome contributions! Please follow these steps:

1. **Fork** the repository.
2. **Create a branch** for your feature or bug‑fix:  
   `git checkout -b feature/awesome-feature`
3. **Write tests** for your changes. The project maintains > 90 % coverage.
4. **Run the linting and tests** locally:  
   `npm run lint && npm test`
5. **Commit** with a clear message and **push** to your fork.
6. **Open a Pull Request** against `main`.  
   Include a description of the problem solved, the approach taken, and any relevant screenshots or benchmark results.

### Code style

- Use **Prettier** formatting (`npm run format`).
- Follow the **Airbnb TypeScript** style guide (enforced by ESLint).
- Keep public API surface minimal and well‑documented.

### Reporting issues

- Use the GitHub **Issues** tab.
- Include the version of `krr-read`, Node.js version, and a minimal reproducible example.

---

## License

Distributed under the **MIT License**. See `LICENSE` for full text.

```
MIT License

Copyright (c) 2026 Samy Alderson

Permission is hereby granted, free of charge, to any person obtaining a copy...
```

---

## Contact & Support

- **Author:** Samy Alderson – [GitHub](https://github.com/samyalderson)  
- **Email:** samy.alderson@example.com  
- **Documentation:** https://github.com/samyalderson/krr-read/wiki  
- **Chat:** Join the discussion on the repository's **Discussions** tab for feature ideas and help.

--- 

*Happy reading!*