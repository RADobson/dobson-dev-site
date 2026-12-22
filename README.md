# Dobson Development

[Dobson Development](https://dobsondevelopment.com.au/) offers custom software for Australian businesses, with engineering in Japan. The homepage leads with “Own your software.”

## Website

GitHub Pages publishes the static files on `main` at the domain in `CNAME`. No build step is required for the homepage.

- `index.html` includes the layout, inline crane mark, favicon, code and hosting terms at `/#ownership`, the fixed price panel at `/#price`, four working acceptance tests at `/#projects`, delivery steps at `/#terms` and the email brief and contact card at `/#contact`. The legacy links `/#proof` and `/#demo` land on the tests. `menu.html` redirects to the tests.
- The four tests compute their answers in the browser from the `jobs` object at the end of `index.html`. "Add a bug" runs the same code with one planted fault. All data is sample data.
- The garden pictures are `assets/images/hero-wide.webp`, `hero-tall.webp` (portrait screens), `garden-close.webp` and `sheet-garden.webp`. `tools/garden/` renders them from `nocturne.jpg`, `assets/images/crane.webp` and `sheet.webp`. `pause.webp` is the first three panels of `manga/08.jpg`.
- The red seal reads 合格, a pass mark. The vertical line in the contact section reads ソフトウェアを、自分のものに。, make your software your own. Both are drawn as outlines, so no Japanese font is loaded.
- `assets/images/og-garden.jpg` is the social preview, a 1200 × 630 screenshot of `tools/og/garden.html`.
- Headings are set in Shippori Mincho and text in Zen Kaku Gothic New, both under the SIL Open Font License and self-hosted under `assets/fonts/`.
- `white-paper/` and `cyber/` are redirects to the homepage. Both were retired on 22 December 2026. `cyber/sw.js` clears the old Hack Attack Track app from visitors’ devices. The full versions are in the git history at commit `bdb2349`.

## Checks

Serve the repository root locally and check the homepage on a phone and a desktop. Verify the menu, white paper and Hack Attack Track redirects, and all four tests with and without the bug. Check the project links and each episode at `/manga/#01` to `/manga/#08` with mobile and desktop controls. Check that the Contact download matches the public email, business name and legal entity.

Keep private planning files, briefs and customer data outside this public repository.
