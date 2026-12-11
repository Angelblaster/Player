EasyRPG Player (Nintendo Switch) - 한국어 패치
==================================================

RPG 만들기 2000/2003 게임을 스위치에서 실행하는 홈브류입니다.
원본: https://github.com/EasyRPG/Player


■ 설치

  easyrpg-player 폴더를 SD 카드의 /switch/ 안에 넣습니다.

    /switch/easyrpg-player/easyrpg-player.nro


■ 게임 넣는 법

  게임 폴더(RPG_RT.ldb 파일이 들어 있는 폴더) 또는 게임을 압축한
  ZIP 파일을 /switch/easyrpg-player/ 안에 넣으면 목록에 나타납니다.

  RTP가 필요한 게임은 RTP를 아래 위치에 넣습니다.

    /switch/easyrpg-player/rtp/2000/
    /switch/easyrpg-player/rtp/2003/


■ 한글 파일 이름에 대하여 (중요)

  스위치 시스템은 SD 카드의 폴더 목록을 읽을 때 한글처럼 영문이 아닌
  이름의 파일과 폴더를 알려 주지 않습니다. (홈브류 공통 제약)
  그래서 한글 이름의 그림/음악 파일을 쓰는 게임은 아래 방법으로 넣어 주세요.

  방법 1) ZIP 파일로 넣기 (권장, 가장 확실함)
    - PC에서 게임 폴더를 ZIP으로 압축해서 넣습니다.
    - ZIP 파일 이름은 영문/숫자로 지어 주세요. (예: mygame.zip)
    - ZIP 안의 한글 파일 이름은 그대로 두면 됩니다.
    - 세이브는 ZIP 옆에 생기는 "ZIP 이름.save" 폴더에 저장됩니다.
      (예: mygame.zip.save)

  방법 2) 폴더째로 넣기
    - 게임 폴더 이름만 영문/숫자로 바꿔 주세요. (예: mygame)
    - 폴더 안의 한글 파일은 이 빌드가 이름으로 직접 찾아서 엽니다.
    - 이 방법으로 그림이나 음악이 나오지 않으면 방법 1을 사용해 주세요.

  글자가 깨져 보이는 한국어 게임은 게임 폴더의 RPG_RT.ini 파일 맨 끝에
  아래 두 줄을 추가하면 됩니다.

    [EasyRPG]
    Encoding=949


■ 원본과 다른 점

  - 메뉴와 설정 화면, 주요 안내 문구를 한국어로 번역
  - HOME 메뉴에서 소프트웨어를 종료할 때 오류가 나던 문제 수정
  - 폴더 목록에 나타나지 않는 한글 이름 파일을 직접 찾아 여는 기능 추가
  - 게임을 폴더째로 넣었을 때 음악이 재생되지 않던 문제 수정


■ 라이선스

  EasyRPG Player는 GPLv3 라이선스로 배포됩니다.
  소스 코드: https://github.com/Angelblaster/Player
