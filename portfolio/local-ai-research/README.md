# Local AI Research Desk

A five-role research workflow made with Node.js, a lightweight HTML dashboard and Ollama. Each specialist gets a separate local model call. The manager reviews all four reports, while the skeptic evaluates the original input independently.

This is the original December 28, 2026 research mode, not the later job application extension (which includes personal information). It runs on Windows and uses a local model, with no paid API or automatic Internet access. The included example and report use fictional firms.

## Run

Install Node.js and Ollama, start Ollama, and have a local model such as `qwen3:4b-instruct` available. Run `Start.cmd`, or `node server.cjs` then open http://127.0.0.1:48761. The server binds to loopback only; do not expose it to the Internet. See [original instructions](README.txt). The example runs entirely on supplied evidence, so it cannot independently verify factual claims.

## Validation

The original workflow was run locally with five specialist calls against the fictional example. The included model output shows the actual run. The server source also passed Node's syntax check. Human review remains essential; outputs can contain mistakes. No private job application information or live user records is included.
