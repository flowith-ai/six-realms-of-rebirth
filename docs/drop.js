'use strict';

// Match the account and the full decimal ID. Never round an X ID to a Number.
function postKey(input) {
  if (typeof input !== 'string' || input.length > 2048) return null;
  const value = input.trim();
  if (/[\s\\\u0000-\u001f\u007f]/.test(value)) return null;
  const match = /^https:\/\/(?:(?:www|mobile)\.)?x\.com\/([a-z0-9_]{1,15})\/status\/([1-9]\d{0,19})\/?(?:[?#].*)?$/i.exec(value);
  if (!match || !value.split(/[?#]/, 1)[0].includes('/status/')) return null;
  if (match[2].length === 20 && match[2] > '18446744073709551615') return null;
  return match[1].toLowerCase() + '/status/' + match[2];
}

function matchesPost(input, configuredPost) {
  const expected = postKey(configuredPost);
  return expected !== null && postKey(input) === expected;
}

function communityURL(value) {
  if (typeof value !== 'string') return null;
  const match = /^https:\/\/(?:www\.)?(?:flowith\.io|floflo\.me)\/community\/([a-z0-9][a-z0-9_-]*)\/?(?:[?#][^\s\\]*)?$/i.exec(value);
  return match && !/^(?:manage|new|search|settings|people|edit|tags)$/i.test(match[1]) ? value : null;
}

function activate() {
  const byId = id => document.getElementById(id);
  const input = byId('post-url');
  const issue = byId('issue');
  const hint = byId('toast');
  const alternate = byId('language');
  const query = new URL(location.href).searchParams;
  let english = query.get('lang') === 'en';
  let timer;
  let release = null;
  let unlocked = false;
  const t = (zh, en) => english ? en : zh;

  const localized = Array.from(document.querySelectorAll('[data-en]'), el => [el, el.textContent]);
  const labels = Array.from(document.querySelectorAll('[data-label]'), el => [el, el.getAttribute('aria-label')]);
  function localize() {
    document.documentElement.lang = t('zh-Hans', 'en');
    alternate.lang = t('en', 'zh-Hans');
    alternate.textContent = t('EN', '中文');
    alternate.setAttribute('aria-label', t('View in English', '切换为中文'));
    localized.forEach(([el, zh]) => { el.textContent = t(zh, el.dataset.en); });
    labels.forEach(([el, zh]) => { el.setAttribute('aria-label', t(zh, el.dataset.label)); });
    issue.textContent = '';
    hint.textContent = '';
    input.removeAttribute('aria-invalid');
  }
  localize();
  alternate.onclick = () => {
    english = !english;
    localize();
    const url = new URL(location.href);
    if (english) url.searchParams.set('lang', 'en');
    else url.searchParams.delete('lang');
    history.replaceState(null, '', url);
  };

  function notify(text) {
    clearTimeout(timer);
    hint.textContent = text;
    timer = setTimeout(() => { hint.textContent = ''; }, 3000);
  }
  byId('copy').onclick = async () => {
    const url = new URL(location.href);
    url.search = url.hash = '';
    if (english) url.searchParams.set('lang', 'en');
    try {
      if (navigator.share) {
        await navigator.share({ title: document.title, url: url.href });
        return;
      }
      await navigator.clipboard.writeText(url.href);
      notify(t('已复制领取页链接', 'Page link copied'));
    } catch (error) {
      if (error.name !== 'AbortError') window.prompt(t('复制领取页链接', 'Copy the page link'), url.href);
    }
  };

  document.querySelectorAll('.reel button').forEach((button, index, all) => {
    button.onclick = () => {
      if (button.getAttribute('aria-pressed') === 'true') return;
      byId('scene').src = button.querySelector('img').src;
      byId('index').textContent = String(index + 1).padStart(2, '0');
      all.forEach(el => el.setAttribute('aria-pressed', String(el === button)));
    };
  });

  async function loadRelease() {
    if (release) return;
    try {
      const response = await fetch('links.json?v=2', {cache:'no-store', credentials:'omit', redirect:'error'});
      if (!response.ok) return;
      const data = await response.json();
      const post = postKey(data.post);
      const template = communityURL(data.community);
      if (!post || !template || release) return;
      release = {post: 'https://x.com/' + post, template};
      byId('post').href = release.post;
      byId('post').hidden = false;
      byId('claim').hidden = false;
      byId('pending').hidden = true;
    } catch {
      // The closed state is also the fallback for malformed or missing configuration.
    }
  }
  loadRelease();
  document.addEventListener('visibilitychange', () => {
    if (!document.hidden && !release) loadRelease();
  });

  input.oninput = () => {
    issue.textContent = '';
    input.removeAttribute('aria-invalid');
  };
  byId('paste').onclick = async () => {
    try {
      const value = await navigator.clipboard.readText();
      if (!postKey(value)) {
        issue.textContent = t('剪贴板里没有有效的 X 帖子链接。', 'Copy a valid X post link first.');
        input.focus();
        return;
      }
      input.value = value.trim();
      input.oninput();
    } catch {
      input.focus();
      issue.textContent = t('请直接粘贴到输入框。', 'Please paste into the field directly.');
    }
  };
  byId('claim').onsubmit = async event => {
    event.preventDefault();
    if (unlocked || !release) return;
    if (!matchesPost(input.value, release.post)) {
      issue.textContent = !postKey(input.value)
        ? t('请粘贴完整的 X 帖子链接，包含 /status/ 和数字编号。', 'Paste an X post link with /status/ and a numeric ID.')
        : t('这条链接与本次发布的原帖不符。请点「打开原帖」复制链接。', 'Use “Open post” to copy the link for this drop.');
      input.setAttribute('aria-invalid', 'true');
      input.focus();
      return;
    }
    unlocked = true;
    const repo = 'https://github.com/flowith-ai/six-realms-of-rebirth';
    byId('archive').href = repo + '/archive/refs/heads/main.zip';
    byId('source').href = repo;
    byId('community').href = release.template;
    byId('community').hidden = false;
    for (const code of ['zh', 'en']) {
      byId(code + '-film').href = repo + '/releases/download/v1.0.0/six-realms-' + code + '.mp4';
    }
    byId('downloads').hidden = false;
    byId('locked-films').hidden = true;
    input.value = '';
    byId('claim').hidden = true;
    byId('available').hidden = false;
    byId('ready').focus();
  };

  const dialog = byId('cinema');
  const movie = byId('video');
  const notice = byId('video-message');
  const tracks = document.querySelectorAll('[data-track]');
  function loadTrack(language) {
    const preview = 'films/' + language + '.mp4';
    const playhead = movie.currentTime || 0;
    if (typeof dialog.showModal !== 'function') {
      location.assign(preview);
      return;
    }
    if (!dialog.open) dialog.showModal();
    tracks.forEach(el => el.setAttribute('aria-pressed', String(el.dataset.track === language)));
    notice.textContent = t('完整预览 · 60 秒', 'Full preview · 60 seconds');
    if (unlocked) {
      byId('video-link').href = byId(language + '-film').href;
      byId('video-link').hidden = false;
    }
    movie.onloadedmetadata = () => {
      if (playhead > 0 && playhead < movie.duration) movie.currentTime = playhead;
    };
    movie.src = preview;
    movie.play().catch(() => {
      if (!movie.paused || !dialog.open || movie.getAttribute('src') !== preview) return;
      notice.textContent = t('请点击播放或下载原片。', 'Press play or download the MP4.');
    });
  }
  byId('play').onclick = () => loadTrack(t('zh','en'));
  tracks.forEach(el => {
    el.onclick = () => {
      if (el.getAttribute('aria-pressed') !== 'true') loadTrack(el.dataset.track);
    };
  });
  movie.onerror = () => {
    if (dialog.open) notice.textContent = t('预览加载失败，请刷新后重试。', 'Could not load the preview. Please refresh.');
  };
  byId('close').onclick = () => dialog.close();
  dialog.onclose = () => {
    movie.onloadedmetadata = null;
    movie.pause();
    movie.removeAttribute('src');
    movie.load();
    byId('play').focus();
  };
}

if (typeof document !== 'undefined') activate();
if (typeof module !== 'undefined') module.exports = {postKey, matchesPost};
