@api
Feature: Search
  In order to find things
  As a user
  I need site search to find content I may see, and only that

  Background:
    Given users:
      | name       | mail                   |
      | oa_seeker  | oa_seeker@example.com  |
    And spaces:
      | title         | visibility |
      | Search Public | public     |
      | Search Hidden | private    |
    And content in spaces:
      | type         | title             | space         | body                          |
      | oa_wiki_page | Zebra handbook    | Search Public | All about zebras.             |
      | oa_wiki_page | Zebra secret plan | Search Hidden | Hidden zebra information.     |

  Scenario: Search finds visible content and hides private content
    Given the search index is up to date
    And I am logged in as "oa_seeker"
    When I visit "search/site/zebra"
    Then I should see "Zebra handbook"
    And I should not see "Zebra secret plan"
