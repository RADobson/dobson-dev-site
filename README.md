# Dobson Kaihatsu

[Dobson Kaihatsu](https://dobsondevelopment.com.au/) is the public brand of Dobson Development Pty Ltd. The homepage leads with “Enterprise cyber projects. One fixed price.”

## Website

GitHub Pages publishes the static files on `main` at the domain in `CNAME`. No build step is required for the homepage.

- `index.html` includes the layout, inline crane mark, favicon, project examples at `/#projects`, delivery terms at `/#terms` and the email brief and contact card at `/#contact`. The original example links now lead to the migration example. `menu.html` redirects visitors to the enterprise offer.
- `crane.jpg` is the 1402 × 1122 blue and violet origami crane for the homepage and social previews. Change both version strings in `index.html` together if the image changes.
- `nocturne.jpg` supplies the lake background. Geist is self-hosted under `assets/fonts/`.
- `cyber/` contains [Hack Attack Track](https://dobsondevelopment.com.au/cyber/), the Australian data breach and scams project. Its app manifest and saved data are independent of the homepage.

## Checks

Serve the repository root locally and check the homepage on a phone and a desktop. Verify the menu redirect, all four example disclosures and the project-specific email subjects. Check the project links and each episode at `/manga/#01` to `/manga/#08` with mobile and desktop controls. Check that the Contact download matches the public email, business name and legal entity.

Keep private planning files, briefs and customer data outside this public repository.

## Earlier material

The earlier white paper has its own source and build scripts in `tools/white-paper/`. The previous social image was built from `tools/og/og.html`. The homepage now uses the crane directly.
