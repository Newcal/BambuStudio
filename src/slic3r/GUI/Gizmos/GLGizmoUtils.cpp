// Bambu Studio port of OrcaSlicer's GLGizmoUtils, reduced to what the texture displacement gizmo
// uses. Orca's wiki and video guide buttons have no Bambu Studio counterpart and draw nothing.
#include "GLGizmoUtils.hpp"
#include "slic3r/GUI/ImGuiWrapper.hpp"
#include "slic3r/GUI/GUI_App.hpp"
#include "slic3r/GUI/GLCanvas3D.hpp"
#include "slic3r/GUI/I18N.hpp"

#include <imgui/imgui.h>
#include <algorithm>
#include <utility>
#include <vector>

namespace Slic3r::GUI::GLGizmoUtils {

// Bambu green, matching the accent Bambu Studio's own gizmos use for primary buttons.
static const ImVec4 BAMBU_GREEN       = ImVec4(0.0f, 0.682f, 0.259f, 1.0f);
static const ImVec4 BAMBU_GREEN_HOVER = ImVec4(0.0f, 0.776f, 0.298f, 1.0f);

void render_tooltip_button(ImGuiWrapper *imgui_wrapper, const GLCanvas3D & /*canvas*/,
                           const std::vector<std::pair<wxString, wxString>> &shortcuts, float /*x*/, float /*y*/)
{
    ImGui::SmallButton("?");
    if (!ImGui::IsItemHovered())
        return;

    float caption_w = 0.f;
    for (const auto &item : shortcuts)
        caption_w = std::max(caption_w, imgui_wrapper->calc_text_size(item.first).x);

    ImGui::BeginTooltip();
    for (const auto &item : shortcuts) {
        imgui_wrapper->text_colored(ImGuiWrapper::COL_ORANGE_LIGHT, item.first);
        ImGui::SameLine(caption_w + ImGui::GetStyle().ItemSpacing.x * 2.f);
        imgui_wrapper->text(item.second);
    }
    ImGui::EndTooltip();
}

void render_wiki_buttons(ImGuiWrapper *, const GLCanvas3D &, const char *, const char *) {}
bool render_wiki_guide_button(const GLCanvas3D &, float, const char *) { return false; }
bool render_video_guide_button(const GLCanvas3D &, float, const char *) { return false; }

void begin_right_aligned_buttons(const std::vector<wxString> &labels)
{
    const ImGuiStyle &style = ImGui::GetStyle();
    float             width = 0.f;
    for (const wxString &label : labels)
        width += ImGui::CalcTextSize(label.ToUTF8().data()).x + style.FramePadding.x * 2.f + style.ItemSpacing.x;
    const float x = ImGui::GetWindowContentRegionMax().x - width + style.ItemSpacing.x;
    if (x > ImGui::GetCursorPosX())
        ImGui::SameLine(x);
}

void push_orca_button_style()
{
    ImGui::PushStyleColor(ImGuiCol_Button, BAMBU_GREEN);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, BAMBU_GREEN_HOVER);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, BAMBU_GREEN_HOVER);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.f, 1.f, 1.f, 1.f));
}

void pop_orca_button_style() { ImGui::PopStyleColor(4); }

bool toolbar_circular_button(ImTextureID textureID, const char *id, float scale)
{
    const float size = 20.f * scale;
    ImGui::PushID(id);
    const bool clicked = ImGui::ImageButton(textureID, ImVec2(size, size));
    ImGui::PopID();
    return clicked;
}

} // namespace Slic3r::GUI::GLGizmoUtils
