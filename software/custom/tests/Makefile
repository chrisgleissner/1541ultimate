# Checks the fork's customizations: the request rewrite, the keyboard LED
# maps, and that every hook in an
# upstream file is still in place after a merge.
CXX ?= g++

.PHONY: test
test:
	@./hooks_test.sh
	@tmp=$$(mktemp); trap 'rm -f "$$tmp"' EXIT; \
	for t in search_headers_test keyboard_layout_test case_layout_test; do \
	  $(CXX) -std=c++11 -fsanitize=address,undefined -fno-sanitize-recover=all \
	    $$t.cc -o "$$tmp" && "$$tmp" || exit 1; \
	done
