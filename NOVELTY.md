# Novelty check — Erdős #536 exact f(657..659), 2026-12-30

Checked before computing and refreshed before publishing.
A negative search is not a priority claim.

## Sources

- OEIS A401118: entry text, b-file (656 terms, f(656)=464) and
  Links inspected 2026-12-30. Links: b-file table N=1..656
  (Mark Ma); erdosproblems.com/536; forum thread 536 (2025–2026);
  Kitamura Lean 5/6 bound; teorth issue #354 (first 45 values);
  Shenghui Yang SCIP guide. No exact values beyond 656 in the
  entry, b-file or Links. Comments note SCIP+HiGHS agreement and
  agreement with branch-and-bound to 186.
- EPAD (erdosproblemaday.com) Dec-2026: submission 8pcnlt
  (reviewed 2026-12-25, VERIFIED as computation but not new):
  exact f(N) for N ≤ 160 and N = 200, 250, 300, all agreeing with
  A401118. No EPAD exact table beyond 656 located.
- Zenodo API query "A401118" (2026-12-30): exactly 1 hit,
  25701198 (2026-12-28) "Open Erdős Problems Wave 6": explicit
  lower-bound witnesses for #536 at N=800 (file contains a
  566-element set; report tables 564), 1000, 1200, 1500, 2000,
  calibration at N=656 matching f(656)=464. No exact values
  beyond 656 claimed there. Its witnesses are cited as the
  lower-bound frontier at larger N; they do not give f(657..659).
- DataCite API (2026-12-30): query titles.title:A401118 → 0 hits.
  Query "Erdos 536" → Wijaya, Zenodo 25177753, claimed Lean proof
  of f(N)=o(N) (asymptotic; not assessed, not used). One further
  DataCite query returned a server error (429-style) — gap:
  DataCite coverage is not exhaustive.
- teorth problems.yaml (local copy): #536 open, prize "no",
  OEIS ["A401118"].
- Own repos: `gh repo list davidbp87-droid` (560 repos,
  2026-12-30): no prior erdos-536 repo.
- Literature: Abbott–Gardner (1967) lower bound; Kitamura (2026)
  f(N) ≤ N − floor(N/6); Wang/Wijaya f(N)=o(N) claims (2026,
  unrefereed/Lean-claimed) — asymptotic, untouched by this finite
  extension.

## Gaps

- erdosproblems.com forum thread 536 not read in full (site
  restricts AI agents); only the OEIS Links summary and search
  snippets were seen.
- DataCite not exhaustive (see server error above); Zenodo search
  is metadata-only.
- GitHub code search not exhaustive for exact tables beyond 656.

## SAT attempt at f(660) (not claimed)

Annealing found a 467-witness in [660] but no 468-witness
(7 attempts, pen 1.8–3.0, 40–60M flips). A Kissat decision run
(deletion vars hitting all 6,333 triangles in [660], sequential-
counter cardinality ≤192 deletions, i.e. f(660)≥468; 127,188 vars,
259,856 clauses) timed out at 240 s with no SAT/UNSAT answer.
So f(660) ∈ {467,468} remains open here and nothing about
N ≥ 660 is claimed. Unlock: longer/better SAT or CP-SAT decision
run, or a 468-witness by stronger local search.
