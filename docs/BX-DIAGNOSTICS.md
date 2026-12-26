# BX-DIAGNOSTICS v1

## What is collected
The browser sends a report only after the user presses **Enviar relatório (opcional)**. The payload is limited to the public diagnostic version and up to 16 allowlisted findings (key, state, short message). It does not include pairing codes, bearer tokens, PS4 configuration, IP addresses, URLs entered by the user, gameplay, audio, video, or browser storage.

## Storage
The Cloudflare Durable Object stores the newest 50 reports and prunes reports older than 14 days when a new report arrives. Reports are stored under `bx-diagnostics-reports-v1` in the existing pairing-room Durable Object. They can be inspected in the Cloudflare dashboard's Durable Objects storage tools.

## Endpoint
`POST /v1/diagnostics/report` is HTTPS-only, CORS-restricted to the GitHub Pages origin, body-limited, and schema-validated. It does not require a console token because reports are opt-in and contain no authentication material. Configure Cloudflare rate limits for this route before broad public release.

## Important limits
This first stage diagnoses browser/backend readiness and stores reports. It does not inspect encrypted media frames, prove that the PS4 is the media source, or automatically change firmware, PKG files, or console settings. Native PKG logs remain local until a separately reviewed export/consent flow is implemented. A report is evidence for engineering review, not an automatic fix.

## Deployment
1. Review and merge the feature branch.
2. Deploy the updated cloudflare/pairing-worker.mjs to the existing Worker.
3. Publish the updated GitHub Pages site.
4. Run the browser diagnostic and explicitly submit a report.
5. Inspect the Durable Object storage key above.