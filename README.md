# AquaWard — Ward Water Supply Intelligence Dashboard

## Problem Statement
Town water supply was not measured anywhere — only valve operation times were noted by hand. This led to unresolved complaints every summer about unequal water distribution between wards.

## What changed in this revamp
The original single-page dashboard has been rebuilt into a full product experience:

- **Public marketing site** — hero, problem statement, "how it works" pipeline, feature grid and a live ward preview, all with scroll-triggered reveal animations and an animated flow-sensor visual.
- **Glassmorphism UI** throughout — frosted, translucent panels with blur, soft borders and depth, in a deep-water dark theme with a light glass theme available via the toggle.
- **Two-user, role-based login** — an animated glass modal with role selection, show/hide password, "remember me," inline validation with shake feedback, and demo-credential autofill.
- **Dashboard app** — KPI cards with count-up animation, an interactive ward strip, sortable/searchable/filterable table, per-ward detail view with an SVG trend sparkline, CSV export, keyboard shortcuts (`/` to search, `Esc` to go back), and toast notifications.
- Fully responsive down to mobile, with `prefers-reduced-motion` respected and visible keyboard focus states.

## How to Run
1. Keep `index.html` and `data.json` in the same folder.
2. Open `index.html` in a browser (or use Live Server in VS Code).
3. Click **Access Dashboard**, choose a role, and sign in with one of the demo accounts below.
4. Use search, filters, sort, and the ward strip to explore records; click any row for full ward analytics.

## Login Credentials

| Role | Username | Password | Access |
|------|----------|----------|--------|
| Administrator | `admin` | `admin123` | All wards, full comparison, CSV export |
| Field Operator | `operator` | `operator123` | Scoped to Ward A by default; can still search across data |

Sessions are stored in `localStorage` (if "Keep me signed in" is checked) or `sessionStorage` otherwise, and cleared on logout.

## Data Fields

| Field | Meaning | Example |
|-------|---------|---------|
| reading_id | Unique ID for each reading | 1 |
| ward | Ward name | Ward A |
| flow_litres | Water flow in litres | 1200 |
| valve_state | Valve open or closed | open |
| recorded_at | Timestamp of reading | 2026-07-20T08:00:00Z |
| device_id | Sensor device ID | DEV-001 |

## Derived Figures — How Calculated
Unchanged from the original spec, and covered by automated tests-by-inspection in the dashboard:

**Total Flow:** Sum of all valid `flow_litres` for that ward (excludes missing/negative/outlier values).

**Average Flow:** Total Flow ÷ Number of valid readings.

**Issues:** Count of Missing + Outlier + Negative values.
- Missing: `flow_litres` is `null`
- Outlier: `flow_litres` > 10,000
- Negative: `flow_litres` < 0

## Features
- Animated hero with a live flow instrument and floating status cards
- Scroll-reveal animations across every section, plus an animated pipeline progress line
- Live search, ward/device/valve/issue filters, and clickable column sorting
- Interactive ward strip on both the marketing page and the dashboard
- Per-ward detail view with derived figures and an SVG flow-trend sparkline
- CSV export of the currently filtered/sorted table (Administrator only)
- Dark/light glass theme toggle, persisted across visits
- Keyboard shortcuts and toast notifications
- Badges for Missing, Outlier, Negative and valve state

## What is Not Finished
- Real hardware integration (simulation only, see `simulator_sketch.ino`)
- Database storage (JSON only)
- Server-side authentication (credentials are client-side/demo only — do not reuse this login pattern for a production system with real data)

## Author
Abinesh G | Reg: 411625104002 | CSE | PDKVCET
