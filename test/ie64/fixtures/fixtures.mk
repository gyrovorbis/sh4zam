FX_DIR := test/ie64/fixtures
FX_OUT = $(BUILD)/fx
FX_NAMES := fx_scalar fx_trig fx_vector fx_quat fx_matrix fx_xmtrx fx_complex fx_abi fx_api fx_fpbuiltins fx_fpext fx_mult
FX_VARIANTS := $(FX_NAMES) $(addsuffix -fail,$(FX_NAMES))
FX_IMAGES = $(addprefix $(FX_OUT)/,$(addsuffix .ie64,$(FX_VARIANTS)))
FX_MAPS = $(FX_IMAGES:.ie64=.map)
FX_HOSTS = $(addprefix $(FX_OUT)/,$(addsuffix .host,$(FX_VARIANTS)))
FX_HOST_CC ?= gcc
FX_STAMP = $(FX_OUT)/commands.stamp
FX_HOST_STAMP = $(FX_OUT)/host-commands.stamp
# The guest objects list their headers in dependency files, but the host
# fixtures depend on every header. Unlike the install, host fixtures see
# shz_mem.h through the umbrella header.
FX_HEADERS = $(wildcard include/sh4zam/*.h include/sh4zam/inline/*.inl.h include/sh4zam/inline/sw/*.inl.h)
FX_HOST_SUPPORT = $(FX_DIR)/fixtures.mk $(FX_DIR)/fx_check.h $(FX_DIR)/fx_unity.h \
                  test/ie64/shz_ie64_guest.h $(FX_HEADERS) source/shz_matrix.inc.c \
                  $(LIB_FULL_SRCS) source/shz_version.c

fx_sources = $(addprefix $(FX_DIR)/,$(if $(filter fx_abi,$(1)),fx_abi_b.c fx_abi_a.c,$(1).c))
fx_variant_sources = $(call fx_sources,$(patsubst %-fail,%,$(1)))
fx_canary = $(if $(filter %-fail,$(1)),-DSHZ_FX_EXPECT_FAIL)
# Each variant compiles its own objects, in $(FX_OUT)/<variant>.
fx_objects = $(patsubst $(FX_DIR)/%.c,$(FX_OUT)/$(1)/%.o,$(call fx_variant_sources,$(1)))
fx_compile = $(call compile,$(TEST_CC) $(call fx_canary,$(1)),$(FX_OUT)/$(1)/$(2).o,$(FX_DIR)/$(2).c)
fx_link = $(TEST_CC) --map "$(FX_OUT)/$(1).map" -o "$(FX_OUT)/$(1).ie64" \
          $(foreach object,$(call fx_objects,$(1)),"$(object)") "$(LIB)"
FX_OBJS = $(foreach variant,$(FX_VARIANTS),$(call fx_objects,$(variant)))
fx_host_command = "$(FX_HOST_CC)" -std=gnu2x $(OPT) -ffp-contract=off -pthread -Iinclude \
                  -DSHZ_FX_HOST $(call fx_canary,$(1)) \
                  -o "$(FX_OUT)/$(1).host" $(call fx_variant_sources,$(1)) -lm

.PHONY: fixtures fixtures-images fixtures-host fixtures-names
check: fixtures

fixtures: fixtures-images
	@result=0; for image in $(foreach image,$(FX_IMAGES),"$(image)"); do \
		case "$$image" in *-fail.ie64) expected=74 ;; *) expected=73 ;; esac; \
		sh test/ie64/run_guest.sh "$(IE64_ENGINE)" "$$image" "$$expected" || result=1; \
		sh test/ie64/run_guest.sh "$(IE64_ENGINE)" "$$image" "$$expected" -nojit || result=1; \
	done; exit "$$result"

fixtures-images: $(FX_IMAGES) $(FX_MAPS)
fixtures-host: $(FX_HOSTS)
fixtures-names:
	@printf '%s\n' $(FX_NAMES)

$(FX_STAMP): FORCE | $(BUILD_MARK)
	@mkdir -p "$(@D)"
	@printf '%s\n' $(foreach name,$(FX_VARIANTS),$(call shell_quote,$(call fx_link,$(name))) \
		$(foreach object,$(call fx_objects,$(name)), \
			$(call shell_quote,$(call fx_compile,$(name),$(basename $(notdir $(object))))))) \
		$(call shell_quote,$(CURDIR)) > "$@.tmp"
	@($(sdk_identity)) >> "$@.tmp"
	@if cmp -s "$@.tmp" "$@"; then rm -f "$@.tmp"; else mv -f "$@.tmp" "$@"; fi

# Host fixtures do not use the SDK, so their stamp records only their commands
# and the checkout's path.
$(FX_HOST_STAMP): FORCE | $(BUILD_MARK)
	@mkdir -p "$(@D)"
	@printf '%s\n' $(foreach name,$(FX_VARIANTS),$(call shell_quote,$(call fx_host_command,$(name)))) \
		$(call shell_quote,$(CURDIR)) > "$@.tmp"
	@if cmp -s "$@.tmp" "$@"; then rm -f "$@.tmp"; else mv -f "$@.tmp" "$@"; fi

.SECONDEXPANSION:
$(FX_OBJS): $(FX_OUT)/%.o: $(FX_DIR)/$$(notdir $$*).c $(FX_STAMP)
	@mkdir -p "$(@D)"
	$(call fx_compile,$(patsubst %/,%,$(dir $*)),$(notdir $*))

$(FX_OUT)/%.ie64 $(FX_OUT)/%.map &: $$(call fx_objects,$$*) $(FX_STAMP) $(LIB)
	@$(fp_same)
	$(call fx_link,$*)

$(FX_OUT)/%.host: $$(call fx_variant_sources,$$*) $(FX_HOST_SUPPORT) $(FX_HOST_STAMP)
	$(call fx_host_command,$*)

-include $(FX_OBJS:.o=.d)
