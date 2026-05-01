#!/bin/bash

#SBATCH --partition=lva

#SBATCH --output=report-2.log

perf stat ./gen-2
