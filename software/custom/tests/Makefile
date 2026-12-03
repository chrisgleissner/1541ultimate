# Checks the fork's customizations: that every hook in an upstream file is still
# in place after a merge, the automatic upstream merge,
# the release fingerprint, the release notes, the request rewrite, the
# LED layouts, the Auto SID timing and the borrowed settings.
CXX ?= g++

.PHONY: test
test:
	@./hooks_test.sh
	@./merge_upstream_test.sh
	@./firmware_fingerprint_test.sh
	@./release_notes_test.sh
	@tmp=$$(mktemp); trap 'rm -f "$$tmp"' EXIT; \
	for t in search_headers_test keyboard_layout_test case_layout_test sid_override_test sid_autoconfig_order_test; do \
	  $(CXX) -std=c++11 -fsanitize=address,undefined -fno-sanitize-recover=all \
	    $$t.cc -o "$$tmp" && "$$tmp" || exit 1; \
	done
