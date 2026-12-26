PYTHON ?= python3

.PHONY: start check match doctor next handoff
start:
	$(PYTHON) q3.py start $(if $(DISC),"$(DISC)")
check match doctor next:
	$(PYTHON) q3.py $@
handoff: check
	$(PYTHON) tools/handoff.py
