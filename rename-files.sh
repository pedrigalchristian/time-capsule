#!/usr/bin/env bash
#
# Rename every file in NotOrderedByDate/ to 00001.m4a, 00002.m4a, ... in
# order of modification time (oldest first), so the sound board's track
# numbers follow the recording dates. Renames in place.

declare relative_path="NotOrderedByDate"

files="$(ls -rt $relative_path)"
echo "$files"

declare cnt=1;

while IFS= read -r file; do

    new_name="$(printf "%05d" "$cnt")"
    echo $new_name

    if [[ -f "$relative_path/$file" ]]; then
        echo "Processing: $relative_path/$file";
        mv "$relative_path/$file" "$relative_path/$new_name.m4a"
    fi
    # echo $cnt 

    cnt=$((cnt + 1))  
done < <(ls -rt $relative_path)

files="$(ls -rt $relative_path)"
echo "$files"

