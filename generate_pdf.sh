#!/bin/bash

# Script to generate PDF report from Markdown
# Requires: pandoc and a LaTeX distribution (e.g., MacTeX, TeX Live)

echo "Generating PDF report from REPORT.md..."

# Check if pandoc is installed
if ! command -v pandoc &> /dev/null; then
    echo "Error: pandoc is not installed."
    echo "Install it using:"
    echo "  macOS: brew install pandoc"
    echo "  Ubuntu: sudo apt-get install pandoc"
    exit 1
fi

# Generate PDF
pandoc REPORT.md -o REPORT.pdf \
    --pdf-engine=xelatex \
    -V geometry:margin=1in \
    -V fontsize=11pt \
    -V documentclass=article \
    --toc \
    --toc-depth=2 \
    -V colorlinks=true \
    -V linkcolor=blue \
    -V urlcolor=blue \
    -V toccolor=gray

if [ $? -eq 0 ]; then
    echo "PDF report generated successfully: REPORT.pdf"
else
    echo "Error generating PDF. Trying with pdflatex..."
    pandoc REPORT.md -o REPORT.pdf \
        --pdf-engine=pdflatex \
        -V geometry:margin=1in \
        -V fontsize=11pt \
        -V documentclass=article \
        --toc \
        --toc-depth=2
fi
