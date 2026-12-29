# OMNEX — local inspection reconciliation prototype (v1.2)

A local Windows proof of concept for extracting labeled findings from inspection documents, comparing them with quote and pricing CSVs, and creating reviewable exports. Uses Python, a browser dashboard, pypdfium2, optional Tesseract OCR, Excel/PDF export and a local Ollama model. AI suggestions are checked against the source document rather than treated as authoritative.

## Run the demo

On Windows, install Python and optionally Ollama with `qwen3:4b-instruct`. Review `Start.cmd` and run it. See [the original instructions](Read_me.txt) for details. The supplied PDF and CSVs are fictional training data only. All data remains on the local machine; do not expose the local server publicly.

## Status

Experimental, AI-assisted prototype; the recovered Python source passed a syntax check. This is not a production inspection, compliance, or safety determination system. Human review of the original report is required. No client folders, personal records or production data are included.
