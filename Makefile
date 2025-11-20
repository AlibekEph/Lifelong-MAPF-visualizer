#!/bin/make
# Lifelong variant uses a local openFrameworks checkout under third_party/
OF_ROOT=${CURDIR}/third_party/openFrameworks
OF_INCLUDE=$(OF_ROOT)/libs/openFrameworksCompiled/project/makefileCommon/compile.project.mk
include $(OF_INCLUDE)
