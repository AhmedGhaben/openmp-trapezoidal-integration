#!/bin/bash
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --partition=academic
#SBATCH --job-name=OpenMPIntegration
#SBATCH --output=task4_%j.out
#SBATCH --error=task4_%j.err
set -euo pipefail
cd "${SLURM_SUBMIT_DIR:-$PWD}"
export OMP_DYNAMIC=FALSE
bash benchmark.sh
