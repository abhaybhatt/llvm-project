# SimpleRisc LLVM Backend Thesis

## Complete LaTeX Thesis Report

This directory contains the complete thesis report for the SimpleRisc LLVM Backend and Pipeline Simulator project.

## Structure

```
thesis/
├── main.tex                    # Main document
├── references.bib              # Bibliography
├── README.md                   # This file
└── chapters/
    ├── abstract.tex            # Abstract
    ├── introduction.tex        # Chapter 1: Introduction
    ├── background.tex          # Chapter 2: Background and Related Work
    ├── architecture.tex        # Chapter 3: SimpleRisc Architecture
    ├── implementation.tex      # Chapter 4: LLVM Backend Implementation
    ├── pipeline.tex            # Chapter 5: Pipeline Simulation
    ├── simulator.tex           # Chapter 6: Web-Based Simulator
    ├── results.tex             # Chapter 7: Results and Analysis
    ├── conclusion.tex          # Chapter 8: Conclusion and Future Work
    └── appendix.tex            # Appendices
```

## Compilation

### Prerequisites

Install LaTeX distribution:

**Ubuntu/Debian:**
```bash
sudo apt-get install texlive-full
sudo apt-get install texlive-latex-extra
sudo apt-get install texlive-science
```

**macOS:**
```bash
brew install --cask mactex
```

**Windows:**
Download and install MiKTeX from https://miktex.org/

### Compiling the Thesis

```bash
# Navigate to thesis directory
cd thesis

# Compile (run multiple times for references)
pdflatex main.tex
bibtex main
pdflatex main.tex
pdflatex main.tex

# Or use latexmk (recommended)
latexmk -pdf main.tex
```

### Output

The compiled PDF will be `main.pdf`

## Customization

### Update Title Page

Edit `main.tex` lines 62-81 to update:
- Your name
- Supervisor name
- University name
- Date

### Add Your Data

Replace placeholder data in:
- `chapters/results.tex` - Add your actual benchmark results
- `chapters/abstract.tex` - Customize abstract
- `references.bib` - Add additional references

### Figures and Tables

To add figures:
1. Create `figures/` directory
2. Add images (PDF, PNG, JPG)
3. Reference in chapters:

```latex
\begin{figure}[H]
\centering
\includegraphics[width=0.8\textwidth]{figures/your_image.pdf}
\caption{Your Caption}
\label{fig:your_label}
\end{figure}
```

## Content Overview

### Chapter 1: Introduction
- Motivation and problem statement
- Objectives and scope
- Contributions

### Chapter 2: Background
- RISC architecture principles
- LLVM compiler infrastructure
- Pipeline concepts and hazards
- Related work

### Chapter 3: Architecture
- SimpleRisc ISA specification
- Register file and instruction formats
- Pipeline organization
- Memory and calling convention

### Chapter 4: Implementation
- LLVM backend components
- Target description (TableGen)
- Instruction selection
- Register allocation
- Frame lowering

### Chapter 5: Pipeline Simulation
- Pipeline simulator design
- RAW hazard detection
- Data-lock mechanism
- Performance metrics

### Chapter 6: Web Simulator
- Technology stack (React, TypeScript, Tailwind)
- UI/UX design
- Component architecture
- Visualization features

### Chapter 7: Results
- Compilation success rates
- Performance metrics (CPI, code size)
- Architecture comparisons
- Benchmark analysis

### Chapter 8: Conclusion
- Summary of contributions
- Limitations
- Future work
- Impact and applications

### Appendices
- Installation guide
- Usage examples
- Instruction reference
- API documentation
- Troubleshooting

## Page Count

Approximate page count: **120-150 pages**

## Formatting

- Font: 12pt
- Paper: A4
- Margins: 1.5" left, 1" right/top/bottom
- Line spacing: 1.5 (in body text)
- Citation style: Plain (numbered)

## Tips

1. **Compile frequently** to catch errors early
2. **Use labels and refs** for cross-references
3. **Add your own data** from actual experiments
4. **Include screenshots** of the simulator
5. **Proofread** carefully before final submission

## Presentation Slides

To create presentation slides from this thesis:

```bash
# Create a Beamer presentation
# See presentation/ directory (to be created)
```

## License

This thesis template and content are provided for educational purposes.

## Contact

For questions or issues:
- GitHub: https://github.com/abhaybhatt/llvm-project
- Email: [your-email@university.edu]

## Acknowledgments

- LLVM Project for excellent documentation
- Thesis advisor for guidance
- Open-source community for tools and libraries

---

**Good luck with your thesis defense!** 🎓
