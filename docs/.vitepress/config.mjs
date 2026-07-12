import { defineConfig } from 'vitepress'

// If you deploy to GitHub Pages under a project path, set `base` to
// '/<repo-name>/'. Left as '/' for local preview and root deployments.
export default defineConfig({
  lang: 'en-US',
  title: 'My Hunter',
  description: 'The Duck Hunt Legacy — a 2D shooting game in C with CSFML.',
  lastUpdated: true,
  cleanUrls: true,

  themeConfig: {
    nav: [
      { text: 'Guide', link: '/guide/introduction' },
      { text: 'Architecture', link: '/architecture/overview' },
      { text: 'Reference', link: '/reference/state' },
      { text: 'FAQ', link: '/faq' },
      { text: 'Contributing', link: '/contributing' }
    ],

    sidebar: [
      {
        text: 'Guide',
        collapsed: false,
        items: [
          { text: 'Introduction', link: '/guide/introduction' },
          { text: 'Getting started', link: '/guide/getting-started' },
          { text: 'Controls', link: '/guide/controls' }
        ]
      },
      {
        text: 'Architecture',
        collapsed: false,
        items: [
          { text: 'Overview', link: '/architecture/overview' },
          { text: 'The game loop', link: '/architecture/game-loop' },
          { text: 'Event handling', link: '/architecture/events' },
          { text: 'Rendering', link: '/architecture/rendering' },
          { text: 'Resource management', link: '/architecture/resources' }
        ]
      },
      {
        text: 'Reference',
        collapsed: false,
        items: [
          { text: 'Game state (hun_t)', link: '/reference/state' },
          { text: 'Modules', link: '/reference/modules' },
          { text: 'Key functions', link: '/reference/functions' }
        ]
      },
      {
        text: 'Project',
        collapsed: false,
        items: [
          { text: 'FAQ', link: '/faq' },
          { text: 'Contributing', link: '/contributing' }
        ]
      }
    ],

    outline: { level: [2, 3], label: 'On this page' },

    search: { provider: 'local' },

    socialLinks: [
      {
        icon: 'github',
        link: 'https://github.com/Jordanamouzoun/MY_HUNTER'
      }
    ],

    footer: {
      message: 'Built with VitePress.',
      copyright: 'My Hunter — a learning project.'
    }
  }
})
