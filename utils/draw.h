#ifndef UNTURNED_DRAW_H
#define UNTURNED_DRAW_H

namespace unturned {
    namespace ddraw {
        void OutlineText(ImDrawList *draw, ImVec2 pos, ImColor color, const char *text, bool centered = true) {
            ImVec2 size = ImGui::CalcTextSize(text);
            ImVec2 p = centered ? ImVec2(pos.x - size.x * 0.5f, pos.y) : pos;

            draw->AddText(ImVec2(p.x - 1, p.y - 1), ImColor(0, 0, 0, 255), text);
            draw->AddText(ImVec2(p.x + 1, p.y - 1), ImColor(0, 0, 0, 255), text);
            draw->AddText(ImVec2(p.x - 1, p.y + 1), ImColor(0, 0, 0, 255), text);
            draw->AddText(ImVec2(p.x + 1, p.y + 1), ImColor(0, 0, 0, 255), text);
            draw->AddText(p, color, text);
        }

        void OutlineLine(ImDrawList *draw, ImVec2 from, ImVec2 to, ImColor color, float thickness = 1.f) {
            ImColor outline(0, 0, 0, 255);

            draw->AddLine(from, to, outline, thickness + 2.f);
            draw->AddLine(from, to, color, thickness);
        }

        void DrawCorneredBox(float X, float Y, float W, float H, ImColor color, float thickness) {
            float lineW = W / 3.f;
            float lineH = H / 3.f;
            auto *dl = ImGui::GetBackgroundDrawList();
            ImColor outline(0, 0, 0, 200);

            // draw black outline version offset by 1px
            auto DrawCornerLines = [&](ImColor c, float off) {
                dl->AddLine(ImVec2(X - 1 - off, Y - off), ImVec2(X - 1 - off, Y + lineH + off), c, thickness);
                dl->AddLine(ImVec2(X - 1 - off, Y - off), ImVec2(X + lineW + off, Y - 1 - off), c, thickness);
                dl->AddLine(ImVec2(X + W - lineW - off, Y - 1 - off), ImVec2(X + W + 1 + off, Y - 1 - off), c,
                            thickness);
                dl->AddLine(ImVec2(X + W + 1 + off, Y - off), ImVec2(X + W + 1 + off, Y + lineH + off), c, thickness);
                dl->AddLine(ImVec2(X - 1 - off, Y + H - lineH - off), ImVec2(X - 1 - off, Y + H + 1 + off), c,
                            thickness);
                dl->AddLine(ImVec2(X - 1 - off, Y + H + 1 + off), ImVec2(X + lineW + off, Y + H + 1 + off), c,
                            thickness);
                dl->AddLine(ImVec2(X + W - lineW - off, Y + H + 1 + off), ImVec2(X + W + 1 + off, Y + H + 1 + off), c,
                            thickness);
                dl->AddLine(ImVec2(X + W + 1 + off, Y + H - lineH - off), ImVec2(X + W + 1 + off, Y + H + 1 + off), c,
                            thickness);
            };

            DrawCornerLines(outline, 1.f);
            DrawCornerLines(color, 0.f);
        }

        void DrawFilledBox(float X, float Y, float W, float H, ImColor color, float thickness) {
            ImGui::GetBackgroundDrawList()->AddRectFilled(
                ImVec2(X, Y), ImVec2(X + W, Y + H),
                ImColor(10, 10, 10, 80)
            );
        }

        void DrawBox(float X, float Y, float W, float H, ImColor color, float thickness) {
            auto *dl = ImGui::GetBackgroundDrawList();
            ImColor outline(0, 0, 0, 200);

            // outline
            dl->AddRect(ImVec2(X - 1, Y - 1), ImVec2(X + W + 1, Y + H + 1), outline, 0.f, 0, thickness + 1.f);
            // inner
            dl->AddRect(ImVec2(X, Y), ImVec2(X + W, Y + H), color, 0.f, 0, thickness);
        }

        void DrawHealthBar(float boxX, float boxY, float boxH, int health, int maxHealth, ImColor color) {
            float barWidth = 2.f;
            float barGap = 1.5f;
            float barX = boxX - barGap - barWidth;
            float fillRatio = ImClamp((float) health / (float) maxHealth, 0.f, 1.f);
            float fillH = boxH * fillRatio;
            auto *dl = ImGui::GetBackgroundDrawList();

            dl->AddRect(
                ImVec2(barX - 1, boxY - 1),
                ImVec2(barX + barWidth + 1, boxY + boxH + 1),
                ImColor(0, 0, 0, 255), 0.f, 0, 1.5f
            );

            dl->AddRectFilled(
                ImVec2(barX, boxY),
                ImVec2(barX + barWidth, boxY + boxH),
                ImColor(30, 30, 30, 200)
            );

            if (fillH > 0.f) {
                dl->AddRectFilled(
                    ImVec2(barX, boxY + boxH - fillH),
                    ImVec2(barX + barWidth, boxY + boxH),
                    color
                );
            }
        }
        void Draw3DBox(ImDrawList *draw, ImVec2 corners[8], ImColor color, float thickness = 1.f) {
            static const int edges[12][2] = {
                {0,1},{2,3},{4,5},{6,7},
                {0,2},{1,3},{4,6},{5,7},
                {0,4},{1,5},{2,6},{3,7}
            };

            for (auto &e : edges)
                OutlineLine(draw, corners[e[0]], corners[e[1]], color, thickness);
        }

        void DrawOrientedBox(ImDrawList *draw, ImVec2 corners[4], ImColor color, float thickness = 1.f) {
            for (int i = 0; i < 4; i++)
                OutlineLine(draw, corners[i], corners[(i + 1) % 4], color, thickness);
        }
    }
}
#endif //UNTURNED_DRAW_H
