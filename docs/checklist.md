# Security Assessment Checklist

This checklist is intended only for the local OWASP Juice Shop lab in this repository.

## Environment
- [ ] Container is bound to 127.0.0.1 only
- [ ] Target confirmed as http://127.0.0.1:3000
- [ ] No third-party or production systems are in scope

## HTTP / Web review
- [ ] Inspect requests and responses in Burp Proxy
- [ ] Review methods, headers, cookies, parameters and status codes
- [ ] Exercise positive, negative and boundary inputs
- [ ] Map observations to relevant OWASP Top 10 categories

## Automated review
- [ ] Update Nuclei templates
- [ ] Scan only the local lab target
- [ ] Save JSONL output under reports/
- [ ] Parse results with scripts/nuclei_summary.py
- [ ] Manually validate automated findings before reporting

## Reporting
- [ ] Record evidence
- [ ] Assign severity / priority with rationale
- [ ] Add remediation recommendation
- [ ] Retest after changes when applicable
