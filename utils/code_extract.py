import os
import glob

# Directories
PRIVATE_DIR = r'F:\Unreal5\Projects\Exhibition\Source\Exhibition\Private'
PUBLIC_DIR = r'F:\Unreal5\Projects\Exhibition\Source\Exhibition\Public'

# Output settings
CHUNK_LIMIT_CHARS = 30000  # ~8000 tokens (rough estimate)
OUTPUT_BASENAME = 'project_chunk_'
SEPARATOR = '\n' + '*' * 80 + '\n'

def get_base(filename):
    return os.path.splitext(os.path.basename(filename))[0]

# Find all .h and .cpp files
h_files = {get_base(f): f for f in glob.glob(os.path.join(PUBLIC_DIR, '*.h'))}
cpp_files = {get_base(f): f for f in glob.glob(os.path.join(PRIVATE_DIR, '*.cpp'))}


# Pair up by base name
all_class_names = sorted(set(h_files.keys()) | set(cpp_files.keys()))

chunks = []
current_chunk = ""
current_chunk_len = 0
chunk_idx = 1

for class_name in all_class_names:
    header_content = ""
    cpp_content = ""

    if class_name in h_files:
        with open(h_files[class_name], 'r', encoding='utf-8') as f:
            header_content = f.read()
    if class_name in cpp_files:
        with open(cpp_files[class_name], 'r', encoding='utf-8') as f:
            cpp_content = f.read()
    
    entry = f"Class_name: {class_name}\n"
    entry += "header:\n" + header_content + "\n"
    entry += "cpp:\n" + cpp_content + "\n"
    entry += SEPARATOR

    # --- CHUNKING LOGIC UPDATE ---
    # If this entry would overflow the current chunk, finish and start a new chunk
    if current_chunk and (current_chunk_len + len(entry) > CHUNK_LIMIT_CHARS):
        output_filename = f"{OUTPUT_BASENAME}{chunk_idx}.txt"
        with open(output_filename, 'w', encoding='utf-8') as out_f:
            out_f.write(current_chunk)
        print(f"Wrote {output_filename} ({current_chunk_len} chars)")
        chunk_idx += 1
        current_chunk = ""
        current_chunk_len = 0

    # Now safe to add the entry (even if it's large itself)
    current_chunk += entry
    current_chunk_len += len(entry)


# Write last chunk
if current_chunk:
    output_filename = f"{OUTPUT_BASENAME}{chunk_idx}.txt"
    with open(output_filename, 'w', encoding='utf-8') as out_f:
        out_f.write(current_chunk)
    print(f"Wrote {output_filename} ({current_chunk_len} chars)")
