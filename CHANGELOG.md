# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased] - 2026-11-30

### Generated from commit range: `HEAD`

### Features

- [70ffe36](https://github.com/LuisGrigore/ft_irc/commit/70ffe366d8bf4d41fbb00cde3448a87c1a6e599e) implemented channel system Closes #30 (**FEAT-006**) [Closes #30](https://github.com/LuisGrigore/ft_irc/issues/30)
- [7094b3b](https://github.com/LuisGrigore/ft_irc/commit/7094b3bdbf6afb2d5d9035dd126a691727145d82) implemented ChannelBroadcastManager Closes #227 (**FEAT-042**) [Closes #227](https://github.com/LuisGrigore/ft_irc/issues/227)
- [c188aa4](https://github.com/LuisGrigore/ft_irc/commit/c188aa4fbddedc9fca5b75e820b66613fe3690d8) implemented ClientSystem Closes #34 (**FEAT-007**) [Closes #34](https://github.com/LuisGrigore/ft_irc/issues/34)
- [10c17af](https://github.com/LuisGrigore/ft_irc/commit/10c17af31500071d6f3530fa15c32231ab2869da) implemented client lifecycle manager Closes #233 (**FEAT-040**) [Closes #233](https://github.com/LuisGrigore/ft_irc/issues/233)
- [aac0b3f](https://github.com/LuisGrigore/ft_irc/commit/aac0b3f8570bc549ee8b8df2f20d13a79f10cc7f) added tests por client lifecycle manager Closes #232 (**FEAT-040**) [Closes #232](https://github.com/LuisGrigore/ft_irc/issues/232)
- [8cbdbc6](https://github.com/LuisGrigore/ft_irc/commit/8cbdbc6fdd7c16bcea2fa8692fc2dfc5847eb488) implemented ChannelSettingsManager Closes #225 (**FEAT-041**) [Closes #225](https://github.com/LuisGrigore/ft_irc/issues/225)
- [7ccf0a5](https://github.com/LuisGrigore/ft_irc/commit/7ccf0a54cd2d4715020233dab389a2b3f8697a31) added ChannelSettingsManager tests Closes #224 (**FEAT-041**) [Closes #224](https://github.com/LuisGrigore/ft_irc/issues/224)
- [60c345d](https://github.com/LuisGrigore/ft_irc/commit/60c345dcc6d5e7839ba28f6e3dafb443c3969fcb) implemented ChannelMembershipManager Closes #222 (**FEAT-041**) [Closes #222](https://github.com/LuisGrigore/ft_irc/issues/222)
- [13c8620](https://github.com/LuisGrigore/ft_irc/commit/13c862018601a5f803d0bae0cb84a7c9d7cdeac9) added ChannelMembershipManager tests Closes #221 (**FEAT-041**) [Closes #221](https://github.com/LuisGrigore/ft_irc/issues/221)
- [0faea97](https://github.com/LuisGrigore/ft_irc/commit/0faea9771c6196d9f44f3a8d1c8c388d2a2b6238) implemented ChannelRegistry Closes #23 (**FEAT-005**) [Closes #23](https://github.com/LuisGrigore/ft_irc/issues/23)
- [d6bee56](https://github.com/LuisGrigore/ft_irc/commit/d6bee569d98d7e818306df6a2793fabac2687f60) implemented Channel (**FEAT-005**)
- [8a9dcad](https://github.com/LuisGrigore/ft_irc/commit/8a9dcadcf30483ea5075eb2d554a512c51451b67) implemented PendingIOManager Closes #216 (**FEAT-039**) [Closes #216](https://github.com/LuisGrigore/ft_irc/issues/216)
- [9b11083](https://github.com/LuisGrigore/ft_irc/commit/9b11083ba427cc57e7ed8670fdbcfdea54ed1458) implement RegistrationManager Closes #16 (**FEAT-004**) [Closes #16](https://github.com/LuisGrigore/ft_irc/issues/16)
- [05c2532](https://github.com/LuisGrigore/ft_irc/commit/05c253263857975566a69b76635313c6a99d473c) implemented NickManager (**FEAT-004**)
- [ed8752b](https://github.com/LuisGrigore/ft_irc/commit/ed8752b285857b8620cb086b33f57bdc9a5ab552) implemented AuthenticationManager Closes #12 (**FEAT-003**) [Closes #12](https://github.com/LuisGrigore/ft_irc/issues/12)
- [8cece78](https://github.com/LuisGrigore/ft_irc/commit/8cece7866bad86a45c5faedfded8375aedf64a60) implement Client and ClientRegistry classes Closes #5 (**FEAT-002**) [Closes #5](https://github.com/LuisGrigore/ft_irc/issues/5)
- [7c60ba5](https://github.com/LuisGrigore/ft_irc/commit/7c60ba59dd2718aeda7b60a62ea3ed8a72174661) implemented base and irc exceptions Closes #1 (**FEAT-001**) [Closes #1](https://github.com/LuisGrigore/ft_irc/issues/1)

### Devops

- [3dcd666](https://github.com/LuisGrigore/ft_irc/commit/3dcd6668c8332692975075d4a7adbde6b6f2d1b9) initial commit and project setup

### Hotfixes

- [b38f732](https://github.com/LuisGrigore/ft_irc/commit/b38f7322188350b281a3756855fa1411884420a9) update documentation, fix typeos and fix nick normalization policy
- [1fef743](https://github.com/LuisGrigore/ft_irc/commit/1fef743ebe5d7eb86de4888fcb004746b5216cb2) updated documentation, added clear buffer methods to client and pending io manager
- [6980213](https://github.com/LuisGrigore/ft_irc/commit/698021344730884b72fd8640a1a51ff8136fa3be) added documentation to PendingIOManager
- [c8eeb64](https://github.com/LuisGrigore/ft_irc/commit/c8eeb6433fea7927eb858c06a5a103b422fb33f2) fixed PendingIOManager tests typeo
- [b7f96fe](https://github.com/LuisGrigore/ft_irc/commit/b7f96fe8d5ae5c4f6670bac1fdd1016915a17017) fixed AC-209
- [6f8636a](https://github.com/LuisGrigore/ft_irc/commit/6f8636a7796539b7ba54632c4541ea98ade573f1) fixed implementation plan and deleted obsolete documentation
- [4da1ec4](https://github.com/LuisGrigore/ft_irc/commit/4da1ec4e12070165b361a1791e2b2fd287686900) updated implementation_plan.md with script (**HOTFIX-001**)

### Chore

- [32972c1](https://github.com/LuisGrigore/ft_irc/commit/32972c192d5fd0c56f4a32906c078889f1671b49) update changelog
- [7387250](https://github.com/LuisGrigore/ft_irc/commit/73872506346237fda92eb5b0f23ef8b0065ea9a1) update changelog
- [577ef06](https://github.com/LuisGrigore/ft_irc/commit/577ef065b5844b50c1b6b37c9241db5ce959d4e4) update changelog
- [43a5108](https://github.com/LuisGrigore/ft_irc/commit/43a510835c3f74b02efa08ea9bc0fc96e30bcbf6) update changelog
- [2019da6](https://github.com/LuisGrigore/ft_irc/commit/2019da63b33e871c9173fd0ef8d355b78b4f13fb) update changelog
- [77b279b](https://github.com/LuisGrigore/ft_irc/commit/77b279b01bfcf46e6f2fd429ece6fa3916a60541) update changelog
- [aaad400](https://github.com/LuisGrigore/ft_irc/commit/aaad40039b867c7b74eed483415ec138ee3f95d2) update changelog
- [2d1bec8](https://github.com/LuisGrigore/ft_irc/commit/2d1bec87ab89a16bd8c0adea8e56c363db14ef20) update changelog
- [0f8c22a](https://github.com/LuisGrigore/ft_irc/commit/0f8c22a815c97925ab7e23d2fb15fe5ec845d812) update changelog
- [588cbe3](https://github.com/LuisGrigore/ft_irc/commit/588cbe3e64e43b09a3176673e719a23138c727a4) update changelog
- [45fea44](https://github.com/LuisGrigore/ft_irc/commit/45fea44af1d7c7f67ed977d07cde5b36a30b4955) update changelog
- [0214aae](https://github.com/LuisGrigore/ft_irc/commit/0214aaeee8f53f4c4cb040bdc25ae7aaed17e78c) update changelog
- [9beeaf5](https://github.com/LuisGrigore/ft_irc/commit/9beeaf57ce6cfba08d0188b07d456113e620a267) update changelog
- [e31f707](https://github.com/LuisGrigore/ft_irc/commit/e31f70749addaa68392f9e2413ae1164253e01da) update changelog
- [cc709d5](https://github.com/LuisGrigore/ft_irc/commit/cc709d5407b2f8cb4574f7532418633f325ef2ba) update changelog
- [bca3e93](https://github.com/LuisGrigore/ft_irc/commit/bca3e93bd911eb78e6af5b506bc9e10d2166ad29) update changelog



---

*Generated by `scripts/generate-changelog.sh` on 2026-11-30.*
