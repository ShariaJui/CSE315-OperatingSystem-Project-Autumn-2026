#!/bin/bash
set -e

CPUS=$(nproc)
export OMP_PROC_BIND=close

echo "=== Running Optional Problem D: Asymmetric (70/30) Mode (Detected CPUs: $CPUS) ==="

if [ "$CPUS" -ge 12 ]; then
    export OMP_NUM_THREADS=4
    mpirun -np 1 --cpu-set 0-3 ./hybrid_heat_hpc --mode=asymmetric : \
           -np 1 --cpu-set 8-11 ./hybrid_heat_hpc --mode=asymmetric
else
    export OMP_NUM_THREADS=2
    mpirun --oversubscribe --hostfile hostfile -np 2 ./hybrid_heat_hpc --mode=asymmetric
fi