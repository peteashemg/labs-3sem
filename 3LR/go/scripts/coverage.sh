#!/usr/bin/env bash
# Запуск тестов с покрытием и HTML-отчётом.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p coverage
go test ./... -coverprofile=coverage/cover.out -covermode=atomic
go tool cover -func=coverage/cover.out | tail -1
go tool cover -html=coverage/cover.out -o coverage/coverage.html
echo "HTML-отчёт: coverage/coverage.html"
