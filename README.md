# Dobson Development

[Dobson Development](https://dobsondevelopment.com.au/) offers custom software for Australian businesses, with engineering in Japan. The homepage leads with “Own your software.”

## Website

GitHub Pages publishes the static files on `main` at the domain in `CNAME`. No build step is required for the homepage.

- `index.html` includes the layout, inline crane mark, favicon, code and hosting terms at `/#ownership`, the fixed price panel at `/#price`, four working acceptance tests at `/#projects`, delivery steps at `/#terms` and the email brief and contact card at `/#contact`. The legacy links `/#proof` and `/#demo` land on the tests. `menu.html` redirects to the tests.
- The four tests compute their answers in the browser from the `jobs` object at the end of `index.html`. "Add a bug" runs the same code with one planted fault. All data is sample data.
- `assets/images/crane.webp` and `crane-sm.webp` are cutouts of `crane.jpg`. `sheet.webp` is the bird base crease pattern, textured from the same crane. `pause.webp` is the first three panels of `manga/08.jpg`.
- `assets/images/og-crane.jpg` is the social preview, a 1200 × 630 screenshot of `tools/og/crane.html`.
- `nocturne.jpg` supplies the lake background. Text is set in Geist. Headings use Dobson Wide, a subset of Mona Sans (SIL Open Font License) renamed as the licence asks. Both are self-hosted under `assets/fonts/`.
- `cyber/` contains [Hack Attack Track](https://dobsondevelopment.com.au/cyber/), the Australian data breach and scams project. Its app manifest and saved data are independent of the homepage.

## Checks

Serve the repository root locally and check the homepage on a phone and a desktop. Verify the menu redirect, all four tests with and without the bug, and the project-specific email subjects. Check the project links and each episode at `/manga/#01` to `/manga/#08` with mobile and desktop controls. Check that the Contact download matches the public email, business name and legal entity.

Keep private planning files, briefs and customer data outside this public repository.

## Earlier material

The earlier white paper has its own source and build scripts in `tools/white-paper/`. The previous social image was built from `tools/og/og.html`. The homepage now uses `tools/og/crane.html`.
