#!/usr/bin/env bash
# 
# Modified from ChatGPT
#
# Print the creation date (YYYY-MM-DD) of every file in NotOrderedByDate/.
# The output is used to build include/dates.hpp. Uses macOS (BSD) stat.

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
