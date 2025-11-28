import zstandard as zstd
import json
import csv
import io
import sys

def convert_zst_to_csv(input_zst_path, output_csv_path, limit=10000000):    # 10 million
    """
    Streams a ZST file, extracts specific fields, and writes to CSV.
    limit: Stop after processing this many rows (set to None for all rows)
    """
    
    # Columns we want to extract
    headers = ['id', 'created_utc', 'score']
    
    row_count = 0
    
    print(f"Processing {input_zst_path}...")
    
    try:
        # Open the compressed file in binary mode
        with open(input_zst_path, 'rb') as fh:
            dctx = zstd.ZstdDecompressor()
            
            # Create a stream reader to handle the decompression
            with dctx.stream_reader(fh) as reader:
                # Wrap in TextIOWrapper to handle decoding (bytes -> string) line by line
                text_stream = io.TextIOWrapper(reader, encoding='utf-8')
                
                # Open CSV for writing
                with open(output_csv_path, 'w', newline='', encoding='utf-8') as csvfile:
                    writer = csv.writer(csvfile)
                    writer.writerow(headers)  # Write Header
                    
                    for line in text_stream:
                        try:
                            # Parse JSON
                            data = json.loads(line)
                            
                            # Extract columns safely
                            if 'id' in data and 'created_utc' in data and 'score' in data:
                                row = [
                                    data['id'],
                                    data['created_utc'],
                                    data['score']
                                ]
                                writer.writerow(row)
                                row_count += 1
                                
                                # Progress logging
                                if row_count % 50000 == 0:
                                    print(f"Converted {row_count} rows...", end='\r')
                            
                            # Stop if we hit the limit
                            if limit and row_count >= limit:
                                break
                                
                        except json.JSONDecodeError:
                            continue  # Skip malformed lines
                            
    except FileNotFoundError:
        print(f"Error: The file '{input_zst_path}' was not found.")
        return

    print(f"\nDone! Successfully wrote {row_count} rows to '{output_csv_path}'.")

if __name__ == "__main__":
    # --- CONFIGURATION ---
    INPUT_FILE = "default_set.tgz"  # Replace with your actual filename
    OUTPUT_FILE = "reddit_subset.csv"
    SAMPLE_SIZE = None  # Set to None if you want the WHOLE file
    
    convert_zst_to_csv(INPUT_FILE, OUTPUT_FILE, SAMPLE_SIZE)