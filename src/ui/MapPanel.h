
#pragma once

#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <cmath>
#include <functional>

#include "../ds/DynamicArray.h"
#include "../ds/CustomString.h"

struct MapNode {
    int id;
    int x, y;
    wxString label;
    int type; // 0=Intersection, 1=Hospital, 2=Donor, 3=Hub
};

struct MapEdge {
    int u, v;
    double weight;
};

struct MapHospitalMarker {
    int id;
    int nodeIndex;
    wxString name;
};

enum class DispatchPhase {
    Idle,
    AmbulanceToAccident,
    AmbulanceToHospital,
    BloodVanToHospital
};

class MapPanel : public wxPanel {
public:
    DynamicArray<MapNode> nodes;
    DynamicArray<MapEdge> edges;
    DynamicArray<MapHospitalMarker> hospitals;

    DynamicArray<int> activePath;

    int currentSeg = 0;
    double progress = 0.0;

    int accidentNode = -1;
    int activeTargetHospitalNode = -1;

    DispatchPhase phase = DispatchPhase::Idle;

    wxTimer timer;

    std::function<void(DispatchPhase, int)> onPhaseComplete;

    MapPanel(wxWindow* parent)
        : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(660, 500)),
          timer(this, wxID_ANY) {

        SetBackgroundStyle(wxBG_STYLE_PAINT);
        SetBackgroundColour(wxColour(238, 242, 247));

        initDefaultCity();

        Bind(wxEVT_PAINT, &MapPanel::OnPaint, this);
        Bind(wxEVT_TIMER, &MapPanel::OnTimer, this);
    }

    ~MapPanel() override {
        timer.Stop();
    }

    // ---------------------------------------------------------
    // Initialize city network
    // ---------------------------------------------------------

    void initDefaultCity() {

        nodes.pushBack({0,  85, 250, "HUB: Main Bank", 3});
        nodes.pushBack({1, 210, 105, "D1: Ali (O+)", 2});
        nodes.pushBack({2, 225, 260, "Junc A", 0});
        nodes.pushBack({3, 210, 410, "D2: Sara (A-)", 2});
        nodes.pushBack({4, 385, 115, "H1: Mayo Hosp", 1});
        nodes.pushBack({5, 380, 250, "Junc B", 0});
        nodes.pushBack({6, 385, 400, "Junc C", 0});
        nodes.pushBack({7, 555, 125, "D3: Hamza (B+)", 2});
        nodes.pushBack({8, 565, 265, "H2: DHQ Hosp", 1});
        nodes.pushBack({9, 545, 410, "H3: Jinnah H.", 1});

        edges.pushBack({0, 1, 3.2});
        edges.pushBack({0, 2, 2.0});
        edges.pushBack({0, 3, 3.5});
        edges.pushBack({1, 4, 2.8});
        edges.pushBack({1, 2, 2.2});
        edges.pushBack({2, 5, 2.5});
        edges.pushBack({2, 3, 2.1});
        edges.pushBack({3, 6, 3.0});
        edges.pushBack({4, 5, 2.4});
        edges.pushBack({4, 7, 2.9});
        edges.pushBack({5, 6, 2.6});
        edges.pushBack({5, 8, 3.1});
        edges.pushBack({6, 9, 2.7});
        edges.pushBack({7, 8, 2.3});
        edges.pushBack({8, 9, 2.2});
    }

    void setHospitalMarkers(const DynamicArray<MapHospitalMarker>& markers) {
        hospitals = markers;

        for (int i = 0; i < nodes.size(); i++) {
            nodes[i].type = (i == 0) ? 3 : (i == 1 || i == 3 || i == 7) ? 2 : 0;
        }

        for (int i = 0; i < hospitals.size(); i++) {
            int nodeIndex = hospitals[i].nodeIndex;
            if (nodeIndex < 0 || nodeIndex >= nodes.size()) {
                continue;
            }
            nodes[nodeIndex].type = 1;
        }

        for (int i = 0; i < nodes.size(); i++) {
            int count = 0;
            wxString label = wxString::Format("N%d", i);

            for (int h = 0; h < hospitals.size(); h++) {
                if (hospitals[h].nodeIndex == i) {
                    if (count == 0) {
                        label = hospitals[h].name;
                    } else {
                        label += " + " + hospitals[h].name;
                    }
                    count++;
                }
            }

            if (count > 0) {
                nodes[i].label = label;
            }
        }

        Refresh();
    }

    // ---------------------------------------------------------
    // Start vehicle animation
    // ---------------------------------------------------------

    void startAnimation(
        const DynamicArray<int>& path,
        DispatchPhase newPhase,
        int hospNode = -1
    ) {

        timer.Stop();

        if (path.size() < 2) {
            phase = DispatchPhase::Idle;
            activePath = DynamicArray<int>();
            currentSeg = 0;
            progress = 0.0;
            Refresh();
            return;
        }

        // Validate every node index before starting.
        for (int i = 0; i < path.size(); i++) {
            if (path[i] < 0 || path[i] >= nodes.size()) {
                phase = DispatchPhase::Idle;
                activePath = DynamicArray<int>();
                Refresh();
                return;
            }
        }

        activePath = path;

        phase = newPhase;
        currentSeg = 0;
        progress = 0.0;

        if (hospNode != -1) {
            activeTargetHospitalNode = hospNode;
        }

        timer.Start(30);

        Refresh();
    }

    // ---------------------------------------------------------
    // Reset map
    // ---------------------------------------------------------

    void resetMap() {

        timer.Stop();

        phase = DispatchPhase::Idle;

        accidentNode = -1;
        activeTargetHospitalNode = -1;

        currentSeg = 0;
        progress = 0.0;

        activePath = DynamicArray<int>();

        Refresh();
    }

private:

    // ---------------------------------------------------------
    // Animation timer
    // ---------------------------------------------------------

    void OnTimer(wxTimerEvent&) {

        if (activePath.size() < 2 ||
            currentSeg >= activePath.size() - 1) {

            timer.Stop();

            DispatchPhase finished = phase;

            phase = DispatchPhase::Idle;

            Refresh();

            if (onPhaseComplete) {
                onPhaseComplete(
                    finished,
                    activeTargetHospitalNode
                );
            }

            return;
        }

        progress += 0.035;

        if (progress >= 1.0) {
            progress = 0.0;
            currentSeg++;
        }

        Refresh();
    }

    // ---------------------------------------------------------
    // Check active route
    // ---------------------------------------------------------

    bool isEdgeInActivePath(int u, int v) const {

        for (int i = 0; i < activePath.size() - 1; i++) {

            int a = activePath[i];
            int b = activePath[i + 1];

            if ((a == u && b == v) ||
                (a == v && b == u)) {

                return true;
            }
        }

        return false;
    }

    // ---------------------------------------------------------
    // Hospital building
    // ---------------------------------------------------------

    void drawHospitalBuilding(wxDC& dc, int x, int y) {

        // Shadow
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush(wxColour(190, 198, 210)));

        dc.DrawRoundedRectangle(
            x - 19, y - 13, 40, 32, 3
        );

        // Main body
        dc.SetPen(wxPen(wxColour(65, 80, 100), 2));
        dc.SetBrush(wxBrush(wxColour(255, 255, 255)));

        dc.DrawRectangle(
            x - 20, y - 16, 40, 30
        );

        // Roof
        dc.SetBrush(wxBrush(wxColour(220, 53, 69)));

        dc.DrawRectangle(
            x - 22, y - 21, 44, 6
        );

        // Windows
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush(wxColour(180, 212, 240)));

        dc.DrawRectangle(x - 16, y - 10, 6, 6);
        dc.DrawRectangle(x - 16, y, 6, 6);
        dc.DrawRectangle(x + 10, y - 10, 6, 6);
        dc.DrawRectangle(x + 10, y, 6, 6);

        // Door
        dc.SetBrush(wxBrush(wxColour(55, 70, 90)));

        dc.DrawRectangle(
            x - 4, y + 4, 8, 10
        );

        // Medical cross
        dc.SetBrush(wxBrush(wxColour(220, 40, 55)));

        dc.DrawRectangle(
            x - 2, y - 13, 4, 12
        );

        dc.DrawRectangle(
            x - 6, y - 9, 12, 4
        );
    }

    // ---------------------------------------------------------
    // Main blood bank building
    // ---------------------------------------------------------

    void drawHubBuilding(wxDC& dc, int x, int y) {

        dc.SetPen(wxPen(wxColour(15, 65, 130), 2));
        dc.SetBrush(wxBrush(wxColour(225, 238, 255)));

        dc.DrawRoundedRectangle(
            x - 22, y - 18, 44, 34, 4
        );

        dc.SetBrush(wxBrush(wxColour(13, 110, 253)));

        dc.DrawRectangle(
            x - 24, y - 23, 48, 7
        );

        // Blood drop icon
        wxPoint drop[4];

        drop[0] = wxPoint(x, y - 11);
        drop[1] = wxPoint(x + 7, y + 2);
        drop[2] = wxPoint(x, y + 9);
        drop[3] = wxPoint(x - 7, y + 2);

        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush(wxColour(200, 20, 40)));

        dc.DrawPolygon(4, drop);
    }

    // ---------------------------------------------------------
    // Donor house
    // ---------------------------------------------------------

    void drawDonorHouse(wxDC& dc, int x, int y) {

        // Roof
        wxPoint roof[3];

        roof[0] = wxPoint(x, y - 18);
        roof[1] = wxPoint(x + 17, y - 3);
        roof[2] = wxPoint(x - 17, y - 3);

        dc.SetPen(wxPen(wxColour(25, 110, 50), 2));
        dc.SetBrush(wxBrush(wxColour(40, 167, 69)));

        dc.DrawPolygon(3, roof);

        // Walls
        dc.SetBrush(wxBrush(wxColour(255, 255, 255)));

        dc.DrawRectangle(
            x - 12, y - 3, 24, 17
        );

        // Door
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush(wxColour(40, 167, 69)));

        dc.DrawRectangle(
            x - 3, y + 4, 6, 10
        );
    }

    // ---------------------------------------------------------
    // Ambulance and blood van
    // ---------------------------------------------------------

    void drawVehicle(wxDC& dc, int vx, int vy, bool isBloodVan) {

        // Shadow
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush(wxColour(120, 130, 145)));

        dc.DrawRoundedRectangle(
            vx - 19, vy + 7, 38, 6, 3
        );

        // Vehicle body
        dc.SetPen(
            wxPen(
                isBloodVan
                    ? wxColour(130, 0, 25)
                    : wxColour(20, 50, 110),
                2
            )
        );

        dc.SetBrush(
            wxBrush(
                isBloodVan
                    ? wxColour(195, 20, 45)
                    : wxColour(255, 255, 255)
            )
        );

        dc.DrawRoundedRectangle(
            vx - 20, vy - 10, 40, 20, 4
        );

        // Windshield
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush(wxColour(140, 195, 240)));

        dc.DrawRectangle(
            vx + 6, vy - 7, 10, 8
        );

        if (isBloodVan) {

            // Blood van marking
            dc.SetBrush(wxBrush(*wxWHITE));

            dc.DrawRectangle(
                vx - 14, vy - 2, 16, 4
            );

            dc.DrawRectangle(
                vx - 8, vy - 7, 4, 14
            );

        } else {

            // Ambulance siren
            dc.SetBrush(wxBrush(wxColour(0, 102, 220)));

            dc.DrawRectangle(
                vx - 14, vy - 14, 7, 4
            );

            dc.SetBrush(wxBrush(wxColour(230, 30, 45)));

            dc.DrawRectangle(
                vx - 7, vy - 14, 7, 4
            );

            // Red cross
            dc.SetBrush(wxBrush(wxColour(220, 30, 45)));

            dc.DrawRectangle(
                vx - 11, vy - 5, 4, 10
            );

            dc.DrawRectangle(
                vx - 14, vy - 2, 10, 4
            );
        }

        // Wheels
        dc.SetBrush(wxBrush(wxColour(35, 40, 48)));

        dc.DrawCircle(vx - 11, vy + 10, 5);
        dc.DrawCircle(vx + 11, vy + 10, 5);

        // Wheel centers
        dc.SetBrush(wxBrush(wxColour(200, 205, 215)));

        dc.DrawCircle(vx - 11, vy + 10, 2);
        dc.DrawCircle(vx + 11, vy + 10, 2);
    }

    // ---------------------------------------------------------
    // Main map rendering
    // ---------------------------------------------------------

    void OnPaint(wxPaintEvent&) {

        wxAutoBufferedPaintDC dc(this);

        dc.Clear();

        // City background grid
        dc.SetPen(
            wxPen(wxColour(225, 232, 240), 1)
        );

        for (int gx = 0; gx < 900; gx += 45) {
            dc.DrawLine(gx, 0, gx, 600);
        }

        for (int gy = 0; gy < 600; gy += 45) {
            dc.DrawLine(0, gy, 900, gy);
        }

        // -----------------------------------------------------
        // 1. Draw roads
        // -----------------------------------------------------

        for (int i = 0; i < edges.size(); i++) {

            const MapEdge& e = edges[i];

            if (e.u < 0 || e.u >= nodes.size() ||
                e.v < 0 || e.v >= nodes.size()) {
                continue;
            }

            const MapNode& a = nodes[e.u];
            const MapNode& b = nodes[e.v];

            bool active = isEdgeInActivePath(e.u, e.v);

            if (active) {

                wxColour routeCol =
                    (phase == DispatchPhase::BloodVanToHospital)
                    ? wxColour(200, 20, 45)
                    : wxColour(0, 110, 230);

                dc.SetPen(wxPen(routeCol, 15));

            } else {

                dc.SetPen(
                    wxPen(wxColour(180, 188, 200), 13)
                );
            }

            dc.DrawLine(a.x, a.y, b.x, b.y);

            // Asphalt
            dc.SetPen(
                wxPen(wxColour(78, 86, 98), 9)
            );

            dc.DrawLine(a.x, a.y, b.x, b.y);

            // Road markings
            wxPen dashPen(
                active
                    ? wxColour(255, 230, 100)
                    : wxColour(230, 235, 242),
                2,
                wxPENSTYLE_SHORT_DASH
            );

            dc.SetPen(dashPen);

            dc.DrawLine(a.x, a.y, b.x, b.y);
        }

        // -----------------------------------------------------
        // 2. Road distance labels
        // -----------------------------------------------------

        dc.SetFont(
            wxFont(
                7,
                wxFONTFAMILY_SWISS,
                wxFONTSTYLE_NORMAL,
                wxFONTWEIGHT_BOLD
            )
        );

        for (int i = 0; i < edges.size(); i++) {

            const MapEdge& e = edges[i];

            if (e.u < 0 || e.u >= nodes.size() ||
                e.v < 0 || e.v >= nodes.size()) {
                continue;
            }

            const MapNode& a = nodes[e.u];
            const MapNode& b = nodes[e.v];

            int mx = (a.x + b.x) / 2;
            int my = (a.y + b.y) / 2;

            wxString txt =
                wxString::Format("%.1fkm", e.weight);

            wxSize sz = dc.GetTextExtent(txt);

            dc.SetPen(
                wxPen(wxColour(170, 178, 190), 1)
            );

            dc.SetBrush(
                wxBrush(wxColour(255, 255, 255))
            );

            dc.DrawRoundedRectangle(
                mx - sz.x / 2 - 4,
                my - sz.y / 2 - 2,
                sz.x + 8,
                sz.y + 4,
                4
            );

            dc.SetTextForeground(
                wxColour(40, 48, 60)
            );

            dc.DrawText(
                txt,
                mx - sz.x / 2,
                my - sz.y / 2
            );
        }

        // -----------------------------------------------------
        // 3. Draw buildings and junctions
        // -----------------------------------------------------

        dc.SetFont(
            wxFont(
                8,
                wxFONTFAMILY_SWISS,
                wxFONTSTYLE_NORMAL,
                wxFONTWEIGHT_BOLD
            )
        );

        for (int i = 0; i < nodes.size(); i++) {

            const MapNode& n = nodes[i];

            if (n.type == 1) {

                int hospitalCount = 0;

                for (int h = 0; h < hospitals.size(); h++) {
                    if (hospitals[h].nodeIndex == i) {
                        hospitalCount++;
                    }
                }

                if (hospitalCount <= 1) {
                    drawHospitalBuilding(dc, n.x, n.y);
                } else {
                    int spacing = 28;
                    int offset = -(hospitalCount - 1) * spacing / 2;
                    for (int h = 0; h < hospitals.size(); h++) {
                        if (hospitals[h].nodeIndex == i) {
                            drawHospitalBuilding(dc, n.x + offset, n.y);
                            offset += spacing;
                        }
                    }
                }

            } else if (n.type == 3) {

                drawHubBuilding(
                    dc, n.x, n.y
                );

            } else if (n.type == 2) {

                drawDonorHouse(
                    dc, n.x, n.y
                );

            } else {

                // Junction
                dc.SetPen(
                    wxPen(wxColour(70, 78, 90), 2)
                );

                dc.SetBrush(
                    wxBrush(wxColour(255, 255, 255))
                );

                dc.DrawCircle(
                    n.x, n.y, 11
                );

                dc.SetTextForeground(
                    wxColour(40, 48, 60)
                );

                wxString nid =
                    wxString::Format("N%d", n.id);

                wxSize sz = dc.GetTextExtent(nid);

                dc.DrawText(
                    nid,
                    n.x - sz.x / 2,
                    n.y - sz.y / 2
                );
            }

            // Node label
            wxString lbl = n.label;

            wxSize lsz = dc.GetTextExtent(lbl);

            dc.SetPen(*wxTRANSPARENT_PEN);

            dc.SetBrush(
                wxBrush(wxColour(255, 255, 255))
            );

            dc.DrawRoundedRectangle(
                n.x - lsz.x / 2 - 4,
                n.y + 20,
                lsz.x + 8,
                lsz.y + 4,
                3
            );

            dc.SetTextForeground(
                wxColour(30, 36, 48)
            );

            dc.DrawText(
                lbl,
                n.x - lsz.x / 2,
                n.y + 22
            );
        }

        // -----------------------------------------------------
        // 4. Accident marker
        // -----------------------------------------------------

        if (accidentNode >= 0 &&
            accidentNode < nodes.size()) {

            const MapNode& acc = nodes[accidentNode];

            dc.SetBrush(*wxTRANSPARENT_BRUSH);

            dc.SetPen(
                wxPen(
                    wxColour(235, 25, 35),
                    3,
                    wxPENSTYLE_SHORT_DASH
                )
            );

            dc.DrawCircle(
                acc.x, acc.y, 26
            );

            wxString atxt = "ACCIDENT!";

            wxSize asz = dc.GetTextExtent(atxt);

            dc.SetPen(*wxTRANSPARENT_PEN);

            dc.SetBrush(
                wxBrush(wxColour(220, 30, 45))
            );

            dc.DrawRoundedRectangle(
                acc.x - asz.x / 2 - 5,
                acc.y - 44,
                asz.x + 10,
                asz.y + 4,
                4
            );

            dc.SetTextForeground(*wxWHITE);

            dc.DrawText(
                atxt,
                acc.x - asz.x / 2,
                acc.y - 42
            );
        }

        // -----------------------------------------------------
        // 5. Animated ambulance or blood van
        // -----------------------------------------------------

        if (phase != DispatchPhase::Idle &&
            activePath.size() >= 2 &&
            currentSeg >= 0 &&
            currentSeg < activePath.size() - 1) {

            int aIndex = activePath[currentSeg];
            int bIndex = activePath[currentSeg + 1];

            if (aIndex >= 0 && aIndex < nodes.size() &&
                bIndex >= 0 && bIndex < nodes.size()) {

                const MapNode& a = nodes[aIndex];
                const MapNode& b = nodes[bIndex];

                int vx = static_cast<int>(
                    a.x + (b.x - a.x) * progress
                );

                int vy = static_cast<int>(
                    a.y + (b.y - a.y) * progress
                );

                drawVehicle(
                    dc,
                    vx,
                    vy,
                    phase == DispatchPhase::BloodVanToHospital
                );
            }
        }
    }
};
