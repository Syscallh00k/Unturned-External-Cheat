#ifndef UNTURNED_ITEM_H
#define UNTURNED_ITEM_H

namespace unturned::sdk {
    class Item final {
    public:
        [[nodiscard]] auto SortItem() -> structs::ItemSorted {
            structs::ItemSorted sorted{};
            sorted.id = this->GetID();
            sorted.amount = this->GetAmount();
            sorted.durability = this->GetDurability();
            sorted.name = xorstr_("Unknown");
            sorted.rarity = xorstr_("None");
            sorted.type = xorstr_("None");

            if (global::item_data.empty() || sorted.id == 0)
                return sorted;

            std::string id_token = "ID:" + std::to_string(sorted.id) + ",";

            size_t id_pos = global::item_data.find(id_token);
            while (id_pos != std::string::npos) {
                size_t block_start = global::item_data.rfind('{', id_pos);
                size_t block_end = global::item_data.find('}', id_pos);

                if (block_start == std::string::npos || block_end == std::string::npos)
                    break;

                std::string block = global::item_data.substr(block_start + 1, block_end - block_start - 1);

                auto extract = [&](const std::string &key) -> std::string {
                    std::string search = key + ":";
                    size_t pos = block.find(search);
                    if (pos == std::string::npos) return "";
                    pos += search.size();
                    size_t end = block.find(',', pos);
                    if (end == std::string::npos) end = block.size();
                    std::string val = block.substr(pos, end - pos);
                    if (!val.empty() && val.front() == '"') val.erase(0, 1);
                    if (!val.empty() && val.back() == '"') val.pop_back();
                    return val;
                };

                std::string extracted_id = extract("ID");
                if (!extracted_id.empty() && std::stoi(extracted_id) == sorted.id) {
                    std::string s_name = extract("Name");
                    std::string s_rarity = extract("Rarity");
                    std::string s_type = extract("Type");
                    if (!s_name.empty()) sorted.name = s_name;
                    if (!s_rarity.empty()) sorted.rarity = s_rarity;
                    if (!s_type.empty()) sorted.type = s_type;
                    break;
                }

                id_pos = global::item_data.find(id_token, id_pos + 1);
            }

            return sorted;
        }


        auto GetAmount() -> uint8_t {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item->FindField(xorstr_("amount"))->Offset();

            return drv->Read<uint8_t>((std::uint64_t) this + offset);
        }

        auto GetDurability() -> uint8_t {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item->FindField(xorstr_("quality"))->Offset();

            return drv->Read<uint8_t>((std::uint64_t) this + offset);
        }

        auto GetState() -> uint8_t {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item->FindField(xorstr_("state"))->Offset();

            return drv->Read<uint8_t>((std::uint64_t) this + offset);
        }

        auto GetID() -> std::uint16_t {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::item->FindField(xorstr_("_id"))->Offset();

            return drv->Read<std::uint16_t>((std::uint64_t) this + offset);
        }
    };
}
#endif //UNTURNED_ITEM_H
