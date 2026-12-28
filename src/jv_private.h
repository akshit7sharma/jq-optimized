#ifndef JV_PRIVATE
#define JV_PRIVATE

int jvp_number_cmp(jv, jv);
int jvp_number_is_nan(jv);

/*
 * Inline kind lookup for code inside libjq. jv_get_kind() is a one-line
 * accessor in jv.c, but calls from other files cannot be inlined, and the
 * interpreter and builtins make them constantly. The exported function in
 * jv.c is unchanged (jv.c does not include this header); this only lets
 * internal callers read the same bits directly. The mask matches
 * KIND_MASK in jv.c.
 */
static inline jv_kind jvp_get_kind_inline(jv x) {
  return (jv_kind)(x.kind_flags & 0xF);
}
#define jv_get_kind(x) jvp_get_kind_inline(x)
#define jv_is_valid(x) (jvp_get_kind_inline(x) != JV_KIND_INVALID)

#endif //JV_PRIVATE
