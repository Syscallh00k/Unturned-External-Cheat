#ifndef UNTURNED_VISUALS_ANIMALS_H
#define UNTURNED_VISUALS_ANIMALS_H

namespace unturned::entry::visuals {
    auto DrawAnimals(ImDrawList *draw, const sdk::cache::AnimalCache &c) -> void {
        if (!c.valid || !c.bounds.on_screen) return;

        float box_width = c.bounds.right - c.bounds.left;
        float box_height = c.bounds.bottom - c.bounds.top;
        float center_x = (c.bounds.left + c.bounds.right) * 0.5f;

        if (features::visuals::animals::filled_box)
            ddraw::DrawFilledBox(c.bounds.left, c.bounds.top, box_width, box_height,
                                 ImColor(15.f, 15.f, 15.f, 155.f), 1.f);

        if (features::visuals::animals::box)
            ddraw::DrawBox(c.bounds.left, c.bounds.top, box_width, box_height,
                           ImColor(features::visuals::animals::colors::box[0],
                                   features::visuals::animals::colors::box[1],
                                   features::visuals::animals::colors::box[2], 255.f), 1.f);

        if (features::visuals::animals::corner_box)
            ddraw::DrawCorneredBox(c.bounds.left, c.bounds.top, box_width, box_height,
                                   ImColor(features::visuals::animals::colors::box[0],
                                           features::visuals::animals::colors::box[1],
                                           features::visuals::animals::colors::box[2], 255.f), 1.f);

        if (features::visuals::animals::name && !c.name.empty())
            ddraw::OutlineText(draw, ImVec2(center_x, c.bounds.top - 15),
                               ImColor(features::visuals::animals::colors::name[0],
                                       features::visuals::animals::colors::name[1],
                                       features::visuals::animals::colors::name[2], 255.f),
                               c.name.c_str());

        if (features::visuals::animals::distance) {
            std::string dist_text = std::to_string((int) c.distance) + xorstr_("M");
            ddraw::OutlineText(draw, ImVec2(center_x, c.bounds.bottom + 3),
                               ImColor(features::visuals::animals::colors::distance[0],
                                       features::visuals::animals::colors::distance[1],
                                       features::visuals::animals::colors::distance[2], 255.f),
                               dist_text.c_str());
        }

        if (features::visuals::animals::health_bar) {
            ImColor color = c.health > 75
                                ? ImColor(0, 255, 132, 255)
                                : c.health > 25
                                      ? ImColor(255, 111, 0, 255)
                                      : ImColor(255, 0, 64, 255);
            ddraw::DrawHealthBar(c.bounds.left, c.bounds.top, box_height, c.health, 100, color);
        }
    }
}
#endif //UNTURNED_VISUALS_ANIMALS_H
