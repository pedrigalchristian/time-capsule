#!/usr/bin/env bash
# 
# Modified from ChatGPT

# Specify the directory containing the files
directory="NotOrderedByDate"

# Iterate over each file in the directory
for file in "$directory"/*
do
    # Check if the file is a regular file (not a directory)
    if [ -f "$file" ]; then
        # Get the creation date of the file
        creation_date=$(stat -f "%SB" -t "%Y-%m-%d" "$file")
        echo $creation_date
    fi
done
