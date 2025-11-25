#!/bin/bash

# Thesis Compilation Script
# Compiles the LaTeX thesis with proper bibliography handling

echo "========================================="
echo "  SimpleRisc Thesis Compilation Script  "
echo "========================================="
echo ""

# Check if pdflatex is installed
if ! command -v pdflatex &> /dev/null; then
    echo "Error: pdflatex not found!"
    echo "Please install LaTeX: sudo apt-get install texlive-full"
    exit 1
fi

# Clean previous build
echo "Cleaning previous build..."
rm -f main.pdf main.aux main.log main.toc main.lof main.lot main.bbl main.blg main.out
rm -f chapters/*.aux

# First compilation
echo ""
echo "First compilation pass..."
pdflatex -interaction=nonstopmode main.tex > /dev/null 2>&1
if [ $? -ne 0 ]; then
    echo "Error in first compilation! Check main.log for details."
    pdflatex main.tex
    exit 1
fi

# Bibliography
echo "Processing bibliography..."
bibtex main > /dev/null 2>&1

# Second compilation
echo "Second compilation pass..."
pdflatex -interaction=nonstopmode main.tex > /dev/null 2>&1

# Third compilation (for references)
echo "Third compilation pass..."
pdflatex -interaction=nonstopmode main.tex > /dev/null 2>&1

# Check if PDF was created
if [ -f "main.pdf" ]; then
    echo ""
    echo "========================================="
    echo "  ✓ Compilation successful!              "
    echo "========================================="
    echo ""
    echo "Output: main.pdf"
    echo "Pages: $(pdfinfo main.pdf 2>/dev/null | grep Pages | awk '{print $2}')"
    echo "Size: $(du -h main.pdf | awk '{print $1}')"
    echo ""
    
    # Open PDF if on Linux with display
    if command -v xdg-open &> /dev/null; then
        read -p "Open PDF? (y/n) " -n 1 -r
        echo
        if [[ $REPLY =~ ^[Yy]$ ]]; then
            xdg-open main.pdf &
        fi
    fi
else
    echo ""
    echo "========================================="
    echo "  ✗ Compilation failed!                  "
    echo "========================================="
    echo ""
    echo "Check main.log for error details"
    exit 1
fi

# Clean auxiliary files (optional)
read -p "Clean auxiliary files? (y/n) " -n 1 -r
echo
if [[ $REPLY =~ ^[Yy]$ ]]; then
    echo "Cleaning..."
    rm -f main.aux main.log main.toc main.lof main.lot main.bbl main.blg main.out
    rm -f chapters/*.aux
    echo "Done!"
fi

echo ""
echo "Thesis compilation complete!"
