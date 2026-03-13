import os

ITEMS_DIR = r"D:\SteamLibrary\steamapps\common\Unturned\Bundles\Items"
OUTPUT_FILE = r"E:\The Good Stuff\Current Projects\Unturned\Item Data - py\items.txt"

def parse_dat_file(filepath):
    data = {}
    try:
        with open(filepath, "r", encoding="utf-8-sig", errors="ignore") as f:
            for line in f:
                line = line.strip()
                if not line:
                    continue
                # stop reading once we hit a block section like Blueprints [ or Attachments [
                if line == "[":
                    break
                parts = line.split(None, 1)
                if len(parts) == 2:
                    key = parts[0].strip()
                    value = parts[1].strip()
                    if key not in data:
                        data[key] = value
                elif len(parts) == 1:
                    key = parts[0].strip()
                    if key not in data:
                        data[key] = True
    except Exception as e:
        print(f"Failed to read {filepath}: {e}")
    return data

def main():
    results = []
    skipped = 0

    for root, dirs, files in os.walk(ITEMS_DIR):
        for filename in files:
            if not filename.lower().endswith(".dat"):
                continue

            filepath = os.path.join(root, filename)
            data = parse_dat_file(filepath)

            item_id = data.get("ID")

            if not item_id or not str(item_id).strip().isdigit():
                skipped += 1
                continue

            item_name   = os.path.splitext(filename)[0]
            item_type   = data.get("Type", "None")
            item_rarity = data.get("Rarity", "None")

            entry = (
                f'{{Name:"{item_name}",'
                f'ID:{item_id},'
                f'Rarity:{item_rarity},'
                f'Type:{item_type}}}'
            )
            results.append((int(item_id), entry))

    results.sort(key=lambda x: x[0])

    output = " |\n".join(entry for _, entry in results)

    with open(OUTPUT_FILE, "w", encoding="utf-8") as f:
        f.write(output)

    print(f"Done. {len(results)} items written to {OUTPUT_FILE}")
    print(f"Skipped {skipped} files (no ID, redirect files, cosmetics)")

if __name__ == "__main__":
    main()