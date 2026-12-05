# GenomeScope

GenomeScope is a C++ project for computational analysis of bacterial genomes.

The project explores algorithms for processing DNA sequences and applies them to a concrete problem: identifying genomic features associated with antibiotic resistance in *Escherichia coli*.

## Research objective

Antibiotic resistance is often associated with specific genes and mutations. However, bacterial genomes contain many other variations whose relationship with resistance is less well understood.

The goal of this project is to investigate whether these additional genomic features carry statistically useful information about antibiotic resistance.

We will use publicly available genome and antimicrobial susceptibility data to test this question.

An important part of the study is distinguishing meaningful associations from correlations caused by shared ancestry between bacterial isolates.

## Computational methods

The project will investigate two approaches to genomic feature extraction:

- **Reference-based:** compare bacterial genomes against a reference sequence and identify genetic variants.
- **Reference-free:** represent genomes using k-mers and search for patterns associated with resistance.

The extracted features will be analyzed using statistical tests and machine learning methods.

The two approaches will also be compared in terms of predictive performance, execution time, and memory usage.

## Implementation

The main software will be written in C++20.

Planned components include:

- DNA sequence parsing and processing;
- sequence indexing and alignment;
- k-mer extraction and counting;
- genetic variant representation;
- statistical association testing;
- experiment evaluation and benchmarking.

Python may be used for plotting and auxiliary data analysis.

## Research questions

1. Can genomic features beyond known resistance genes be associated with antibiotic resistance?
2. Do combinations of genomic features provide more information than individual features?
3. How does accounting for bacterial population structure change the observed associations?
4. How do reference-based and reference-free approaches compare?

## Repository structure

```text
GenomeScope/
├── research/
├── data/
├── src/
├── tests/
├── benchmarks/
├── scripts/
├── results/
└── docs/
```

## Scope and limitations

This project investigates statistical associations and predictive signals. It does not assume that a detected association represents a causal mechanism of antibiotic resistance.

All experiments should be reproducible, and both positive and negative findings will be documented.
