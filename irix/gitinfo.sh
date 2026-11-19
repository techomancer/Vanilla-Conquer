#!/bin/sh
# Generate common/gitinfo.cpp from common/gitinfo.cpp.in (CMake does this
# upstream). Run on the host, from the repository root, where git is available.
sha=$(git rev-parse HEAD)
short=$(git rev-parse --short HEAD)
date=$(git log -1 --format=%cI)
author=$(git log -1 --format=%an | sed 's/"/\\"/g')
tag=$(git describe --tags --exact-match 2>/dev/null || true)
tstamp=$(git log -1 --format=%ct)
count=$(git rev-list --count HEAD)
if git diff --quiet HEAD -- 2>/dev/null; then dirty=false; else dirty=true; fi
sed -e "s|@GIT_HEAD_SHA1@|$sha|" -e "s|@GIT_HEAD_SHORT_SHA1@|$short|" \
    -e "s|@GIT_COMMIT_DATE_ISO8601@|$date|" -e "s|@GIT_AUTHOR_NAME@|$author|" \
    -e "s|@GIT_TAG@|$tag|" -e "s|@GIT_COMMIT_TSTAMP@|$tstamp|" \
    -e "s|@GIT_IS_DIRTY@|$dirty|" -e "s|@GIT_RETRIEVED_STATE@|true|" \
    -e "s|@GIT_REV_LIST_COUNT@|$count|" \
    common/gitinfo.cpp.in > common/gitinfo.cpp
