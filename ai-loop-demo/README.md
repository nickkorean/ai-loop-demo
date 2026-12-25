# ai-loop-demo
GNSS 터널 DR 시뮬레이션 + CI 파이프라인 연습 프로젝트
- gnss_sim.c: 터널 구간 신호 끊김 시뮬레이션
- tests/test_gnss.sh: 최대 오차 50m 이하 검증
- .github/workflows/ci.yml: 푸시 시 자동 빌드·테스트
