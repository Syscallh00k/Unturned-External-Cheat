#ifndef UNTURNED_VISUALS_ITEMS_H
#define UNTURNED_VISUALS_ITEMS_H

namespace unturned::entry::visuals {
    auto DrawItems(ImDrawList *draw, const sdk::cache::ItemCache &c) -> void {
        if (!c.valid) return;

        std::string top_text;
        std::string bottom_text;

        if (features::visuals::items::amount)
            top_text += xorstr_("(") + std::to_string((int) c.sorted.amount) + xorstr_("x) ");

        if (features::visuals::items::name)
            top_text += xorstr_("[") + c.sorted.name + xorstr_("]");

        if (features::visuals::items::type)
            top_text += xorstr_("[") + c.sorted.type + xorstr_("]");

        if (features::visuals::items::rarity)
            top_text += xorstr_("[") + c.sorted.rarity + xorstr_("]");

        if (features::visuals::items::durability)
            top_text += xorstr_("(") + std::to_string((int) c.sorted.durability) + xorstr_("%)");

        if (features::visuals::items::distance)
            bottom_text += xorstr_("[") + std::to_string((int) c.distance) + xorstr_("M] ");

        if (!top_text.empty())
            ddraw::OutlineText(draw,
                               ImVec2(c.screen.x, c.screen.y),
                               ImColor(features::visuals::items::colors::top_line[0],
                                       features::visuals::items::colors::top_line[1],
                                       features::visuals::items::colors::top_line[2], 255.f),
                               top_text.c_str());

        if (features::visuals::items::distance && !bottom_text.empty())
            ddraw::OutlineText(draw,
                               ImVec2(c.screen.x, c.screen.y + 15.f),
                               ImColor(features::visuals::items::colors::bottom_line[0],
                                       features::visuals::items::colors::bottom_line[1],
                                       features::visuals::items::colors::bottom_line[2], 255.f),
                               bottom_text.c_str());
    }
}
#endif //UNTURNED_VISUALS_ITEMS_H
