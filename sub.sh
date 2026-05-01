#!/bin/bash

#SBATCH --partition=lva

#SBATCH --output=report-3.log

export OMP_NUM_THREADS=1

perf stat ./gen
