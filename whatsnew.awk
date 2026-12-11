# CHANGELOG.md -> whatsnew.inc: {kind, text}; kind 1 = release, 2 = group, 3 = a line. Markdown marks are dropped.
function clean(s) {
    gsub(/\\/, "\\\\", s); gsub(/"/, "\\\"", s); gsub(/\*\*/, "", s); gsub(/`/, "", s)
    gsub(/\*[^*]+\*/, "&", s)
    while (match(s, /\*[^*]+\*/)) s = substr(s, 1, RSTART - 1) substr(s, RSTART + 1, RLENGTH - 2) substr(s, RSTART + RLENGTH)
    return s
}
function flush() { if (buf != "" && buf !~ /^(Tag|Title|Attach): /) printf "{3, L\"%s\"},\n", clean(buf); buf = "" }
{ sub(/\r$/, "") }
/^# / { flush(); skip = 0; t = $0; sub(/^# FrameShell( \(was [^)]*\))? */, "", t); printf "{1, L\"%s\"},\n", clean(t); next }
/^## / { flush(); t = substr($0, 4); skip = (t == "Download" || t ~ /^Suggested/); if (!skip) printf "{2, L\"%s\"},\n", clean(t); next }
skip { next }
/^- / { flush(); buf = substr($0, 3); next }
/^  +[^ ]/ { if (buf != "") { t = $0; sub(/^ +/, "", t); buf = buf " " t } ; next }
/^[^ #-]/ { flush(); buf = $0; next }
{ flush() }
END { flush() }
