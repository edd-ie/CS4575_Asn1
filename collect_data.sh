#!/bin/bash
# collect_data.sh - Automates the 11 runs required by the rubric

# Configuration
N_VALUES=(500 800 900)
MODES=(0 1 2 4 5 6) # Mode 3 is for sync comparison, run separately
THREADS=(1 2 4 8 12 16 20)
OUT_RAW="results/raw_runs.csv"
OUT_TIMINGS="results/timings.csv"

mkdir -p results
echo "N,Mode,Threads,Run,Time" > $OUT_RAW
echo "N,Mode,Threads,AvgTime" > $OUT_TIMINGS

make clean && make

for n in "${N_VALUES[@]}"; do
    for mode in "${MODES[@]}"; do
        for t in "${THREADS[@]}"; do
            # Skip multi-threads for Mode 0 and 5
            if [[ ($mode -eq 0 || $mode -eq 5) && $t -gt 1 ]]; then continue; fi
            
            export OMP_NUM_THREADS=$t
            sum_time=0
            count=0
            
            echo "Testing N=$n, Mode=$mode, Threads=$t..."
            
            for run in {1..11}; do
                # Capture only the multiplication time from your printf
                output=$(./Asn1 $n $mode | grep "Multiplication:" | awk '{print $2}')
                
                # Record to raw data
                echo "$n,$mode,$t,$run,$output" >> $OUT_RAW
                
                # Discard Run 1, average Runs 2-11
                if [ $run -gt 1 ]; then
                    sum_time=$(echo "$sum_time + $output" | bc -l)
                    ((count++))
                fi
            done
            
            avg_time=$(echo "$sum_time / $count" | bc -l)
            echo "$n,$mode,$t,$avg_time" >> $OUT_TIMINGS
        done
    done
done

echo "Data collection complete. Check the results folder."