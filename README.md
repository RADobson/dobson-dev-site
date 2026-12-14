# Dobson Kaihatsu

[Dobson Kaihatsu](https://dobsondevelopment.com.au/) is the public brand of Dobson Development Pty Ltd. The homepage leads with “How much to fix it?”

## Website

GitHub Pages publishes the static files on `main` at the domain in `CNAME`. No build step is required for the homepage.

- `index.html` includes the layout, inline crane mark, favicon, contact card, the fixed-price terms at `/#terms`, a simulated employee access test at `/#proof` and the previous service desk demo at `/#demo`.
- `crane.jpg` is the 1402 × 1122 blue and violet origami crane for the homepage and social previews. Change both version strings in `index.html` together if the image changes.
- `nocturne.jpg` supplies the lake background. Geist is self-hosted under `assets/fonts/`.
- `cyber/` contains [Hack Attack Track](https://dobsondevelopment.com.au/cyber/), the Australian data breach and scams project. Its app manifest and saved data are independent of the homepage.

## Checks

Serve the repository root locally and check the homepage on a phone and a desktop. Verify pricing, email drafting and both states of the example. Check the project links and each episode at `/manga/#01` to `/manga/#08` with mobile and desktop controls. The old demo URL is retained for existing links. Check that the Contact download matches the public email, business name and legal entity.

Keep private planning files, briefs and customer data outside this public repository.

## Earlier material

The earlier white paper has its own source and build scripts in `tools/white-paper/`. The previous social image was built from `tools/og/og.html`. The homepage now uses the crane directly.
