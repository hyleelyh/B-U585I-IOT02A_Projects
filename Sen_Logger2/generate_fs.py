import os

# Config
SOURCE_DIR = "./Web_Content"
OUTPUT_FILE = "web_resources.h"

def clean_name(name):
    return name.replace(".", "_").replace("-", "_").replace("/", "_").replace("\\", "_")

with open(OUTPUT_FILE, "w") as out:
    out.write("#ifndef WEB_RESOURCES_H\n#define WEB_RESOURCES_H\n\n")
    out.write("#include <stdint.h>\n\n")

    registry = []
    
    # 1. Generate Byte Arrays for Files
    for root, dirs, files in os.walk(SOURCE_DIR):
        for file in files:
            file_path = os.path.join(root, file)
            var_name = "file_" + clean_name(os.path.relpath(file_path, SOURCE_DIR))
            
            with open(file_path, "rb") as f:
                data = f.read()
                
            out.write(f"const uint8_t {var_name}[] = {{\n  ")
            for i, byte in enumerate(data):
                out.write(f"0x{byte:02X}, ")
                if (i + 1) % 16 == 0: out.write("\n  ")
            out.write("\n};\n\n")
            
            # Store Relative Path for the registry
            rel_path = os.path.relpath(file_path, SOURCE_DIR).replace("\\", "/")
            registry.append({'type': 'FILE', 'path': rel_path, 'data': var_name, 'len': len(data)})

    # 2. Generate Directory List (We need to create folders before files)
    # We cheat by inferring directories from file paths in the C code, 
    # OR we can explicitly list them here. Let's use the registry logic below.

    # 3. Create the Registry Struct
    out.write("typedef struct {\n")
    out.write("    const char* path;\n")
    out.write("    const uint8_t* data;\n")
    out.write("    uint32_t length;\n")
    out.write("} WebResource;\n\n")

    out.write("const WebResource web_files[] = {\n")
    for item in registry:
        out.write(f'    {{ "{item["path"]}", {item["data"]}, {item["len"]} }},\n')
    out.write("};\n\n")
    
    out.write(f"#define WEB_FILE_COUNT {len(registry)}\n")
    out.write("#endif // WEB_RESOURCES_H\n")

print(f"Generated {OUTPUT_FILE} with {len(registry)} files.")
