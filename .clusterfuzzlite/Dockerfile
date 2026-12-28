# Copyright the magpie contributors.
# SPDX-License-Identifier: Apache-2.0

FROM gcr.io/oss-fuzz-base/base-builder:v1@sha256:2f901ec4651f33b9b0675469a92722612340df5e08392b8c9dd939543e78d025

# The version of Blood and its checksum are read from the files that CI uses,
# so that an update of Blood has no other place to change.
WORKDIR /blood
COPY workspace.blood .github/actions/blood/action.yml ./
RUN version=$(grep -oP 'toolchain: "\K[^"]+' workspace.blood) \
    && sum=$(grep -oP 'archive=linux-x86_64.tar.gz sum=\K\w+' action.yml) \
    && archive=blood-$version-linux-x86_64.tar.gz \
    && curl -fsSLO --retry 3 "https://github.com/anomalyco/blood/releases/download/v$version/$archive" \
    && echo "$sum  $archive" | sha256sum -c \
    && tar -xzf "$archive" \
    && rm "$archive"
ENV PATH=/blood:$PATH

COPY .clusterfuzzlite/build.sh .clusterfuzzlite/undo.c $SRC/
WORKDIR $SRC/magpie
COPY workspace.blood package.lock ./
COPY app app
COPY core core
COPY fuzz fuzz
COPY tools tools
